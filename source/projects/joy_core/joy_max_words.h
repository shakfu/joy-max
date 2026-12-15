/*
 *  joy_max_words.h -- Joy words that act on Max, shared by [joy] and [joy~].
 *
 *    X out               send X out the object's message outlet
 *    X "name" send       send X to [receive name]
 *    X post              print X in the Max console
 *    "name" getbuf       push each buffer~ channel as a list, channel 1 deepest
 *    L1 .. Ln "name" putbuf   write one list per channel, resizing the buffer~
 *    "expr" graph        compile expr into this object's DSP graph ([joy~] only)
 *    L fill              replace each $name in L with name's values (joy_lists.c)
 *
 *  A name may also be a quoted word, [name], and graph takes a quotation,
 *  [220 sinosc 0.1 *], written out as DSP text. A Max message box strips
 *  double quotes, so these need no \" escapes.
 *
 *  out and send queue their messages; jm_flush sends them after the eval.
 *  Sent at once, a message that comes back into the same object would run
 *  Joy inside a builtin, where a collection can move the caller's nodes.
 *  A list whose first element is a word or string is a message with that
 *  selector: [param freq 220] "synth" send.
 *
 *  joy_code lists these words for completion: HOST_WORDS in
 *  joy_code/tools/gen_joy_words.py.
 *
 *  Include after the Max headers and joy_max_bridge.h.
 */
#ifndef JOY_MAX_WORDS_H
#define JOY_MAX_WORDS_H

#include <stdarg.h>

#include "ext_buffer.h"
#include "joy_lists.h"

#define JM_MAX_MSG_ATOMS  4096
#define JM_MAX_BUF_LEN    (1 << 20) /* frames per channel for getbuf/putbuf */

typedef struct jm_msg {
    struct jm_msg* next;
    t_symbol* dest;     /* NULL: the host's outlet */
    t_symbol* sel;
    long argc;
    t_atom argv[1];
} jm_msg;

/* Compiles expr into the host's DSP graph; 0 with err set on failure. */
typedef int (*jm_graph_fn)(t_object* owner, const char* expr, char* err, size_t errlen);

typedef struct jm_host {
    JoyIO io;           /* first: a builtin finds its host through ctx->io */
    t_object* owner;
    void* outlet;       /* the target of out */
    jm_msg* head;
    jm_msg* tail;
    jm_graph_fn graph;  /* NULL: no graph word */
} jm_host;

static jm_host* jm_host_of(pEnv env)
{
    return (jm_host*)((struct JoyContext*)env)->io;
}

static void jm_host_init(jm_host* h, t_object* owner, void* outlet, jm_graph_fn graph)
{
    memset(h, 0, sizeof *h);
    h->io.user_data = owner;
    h->owner = owner;
    h->outlet = outlet;
    h->graph = graph;
}

/* Raise a Joy runtime error with a formatted message; does not return. */
static void jm_fail(pEnv env, const char* fmt, ...)
{
    char msg[512];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg - 1, fmt, ap);
    va_end(ap);
    strcat(msg, "\n");
    joy_report_error(env, JOY_ERROR_RUNTIME, msg);
    abortexecution_(env, ABORT_RETRY);
}

/* Send one message out an outlet with Max's int/float/list/bang conventions. */
static void jm_outlet_send(void* outlet, t_symbol* sel, long argc, t_atom* argv)
{
    if (sel == gensym("bang"))
        outlet_bang(outlet);
    else if (sel == gensym("int"))
        outlet_int(outlet, atom_getlong(argv));
    else if (sel == gensym("float"))
        outlet_float(outlet, atom_getfloat(argv));
    else if (sel == gensym("list"))
        outlet_list(outlet, NULL, (short)argc, argv);
    else
        outlet_anything(outlet, sel, (short)argc, argv);
}

/*
 * The message for value x: queued, or NULL with err set. A leading symbol is
 * the selector; one number is int or float; nothing is bang.
 */
static jm_msg* jm_msg_new(pEnv env, Index x, t_symbol* dest, char* err, size_t errlen)
{
    long n = jm_flatten(env, x, NULL, 0); /* count only */
    if (n < 0 || n > JM_MAX_MSG_ATOMS) {
        snprintf(err, errlen, n < 0 ? "a number, string, word or list of them"
                                    : "a message of at most 4096 atoms");
        return NULL;
    }
    jm_value* v = (jm_value*)sysmem_newptr((n ? n : 1) * sizeof(jm_value));
    if (!v) {
        snprintf(err, errlen, "memory");
        return NULL;
    }
    jm_flatten(env, x, v, n);
    jm_msg* m = (jm_msg*)sysmem_newptrclear(sizeof(jm_msg) + n * sizeof(t_atom));
    if (!m) {
        sysmem_freeptr(v);
        snprintf(err, errlen, "memory");
        return NULL;
    }
    long first = 0;
    if (n == 0)
        m->sel = gensym("bang");
    else if (v[0].type == 's')
        m->sel = gensym(v[0].v.s), first = 1;
    else if (n == 1)
        m->sel = gensym(v[0].type == 'i' ? "int" : "float");
    else
        m->sel = gensym("list");
    for (long i = first; i < n; i++) {
        t_atom* a = m->argv + (i - first);
        if (v[i].type == 'i')
            atom_setlong(a, (t_atom_long)v[i].v.i);
        else if (v[i].type == 'f')
            atom_setfloat(a, v[i].v.f);
        else
            atom_setsym(a, gensym(v[i].v.s));
    }
    m->argc = n - first;
    m->dest = dest;
    sysmem_freeptr(v);
    return m;
}

static void jm_enqueue(jm_host* h, jm_msg* m)
{
    if (h->tail)
        h->tail->next = m;
    else
        h->head = m;
    h->tail = m;
}

/* Free the queue without sending it. */
static void jm_host_clear(jm_host* h)
{
    jm_msg* m = h->head;
    while (m) {
        jm_msg* next = m->next;
        sysmem_freeptr(m);
        m = next;
    }
    h->head = h->tail = NULL;
}

/*
 * Send the queued messages, in order. The queue is detached first: a message
 * that comes back into the object evaluates with a queue of its own.
 */
static void jm_flush(jm_host* h)
{
    jm_msg* m = h->head;
    h->head = h->tail = NULL;
    while (m) {
        jm_msg* next = m->next;
        if (!m->dest) {
            if (h->outlet)
                jm_outlet_send(h->outlet, m->sel, m->argc, m->argv);
        } else if (m->dest->s_thing) {
            typedmess(m->dest->s_thing, m->sel, (short)m->argc, m->argv);
        }
        sysmem_freeptr(m);
        m = next;
    }
}

/* ---------- buffer~ access ---------- */

/* The buffer~ bound to name, or NULL with err set. Free *ref with object_free. */
static t_buffer_obj* jm_find_buffer(t_object* owner, t_symbol* name, t_buffer_ref** ref,
                                    char* err, size_t errlen)
{
    *ref = buffer_ref_new(owner, name);
    t_buffer_obj* b = *ref ? buffer_ref_getobject(*ref) : NULL;
    if (!b) {
        snprintf(err, errlen, "no buffer~ named '%s'", name->s_name);
        if (*ref)
            object_free(*ref);
        *ref = NULL;
    }
    return b;
}

/*
 * Push each channel of a buffer~ as a list of floats, channel 1 deepest.
 * Samples are copied out under the lock; the lists are built after it.
 * Returns 0 with err set on failure; the stack is then unchanged.
 */
static int jm_getbuf(t_object* owner, pEnv env, t_symbol* name, char* err, size_t errlen)
{
    t_buffer_ref* ref;
    t_buffer_obj* b = jm_find_buffer(owner, name, &ref, err, errlen);
    if (!b)
        return 0;

    float* s = buffer_locksamples(b);
    long frames = s ? (long)buffer_getframecount(b) : 0;
    long nch = (long)buffer_getchannelcount(b);
    if (frames > JM_MAX_BUF_LEN) {
        buffer_unlocksamples(b);
        object_free(ref);
        snprintf(err, errlen, "'%s' has %ld frames (max %ld)", name->s_name, frames,
                 (long)JM_MAX_BUF_LEN);
        return 0;
    }
    double* tmp = NULL;
    if (frames > 0) {
        tmp = (double*)sysmem_newptr(frames * nch * sizeof(double));
        if (!tmp) {
            buffer_unlocksamples(b);
            object_free(ref);
            snprintf(err, errlen, "memory");
            return 0;
        }
        for (long ch = 0; ch < nch; ch++)
            for (long f = 0; f < frames; f++)
                tmp[ch * frames + f] = s[f * nch + ch];
    }
    if (s)
        buffer_unlocksamples(b);
    object_free(ref);

    for (long ch = 0; ch < nch; ch++)
        jm_push_list(env, tmp ? tmp + ch * frames : NULL, frames);
    if (tmp)
        sysmem_freeptr(tmp);
    return 1;
}

/*
 * Pop one list or vector per buffer~ channel (top of stack is the last
 * channel) and write them, resizing the buffer~ to their length. Everything
 * is checked before the stack or the buffer changes. Returns 0 with err set.
 */
static int jm_putbuf(t_object* owner, pEnv env, t_symbol* name, char* err, size_t errlen)
{
    t_buffer_ref* ref;
    t_buffer_obj* b = jm_find_buffer(owner, name, &ref, err, errlen);
    if (!b)
        return 0;

    long nch = (long)buffer_getchannelcount(b);
    long len = -1;
    Index st = env->stck;
    for (long c = 0; c < nch; c++, st = nextnode1(st)) {
        long n = st ? jm_numbers_len(env, st) : -1;
        if (!st || n < 0 || (len >= 0 && n != len)) {
            snprintf(err, errlen,
                     !st   ? "'%s' has %ld channels, so needs %ld lists on the stack" :
                     n < 0 ? "'%s' needs %ld lists or vectors of numbers (one per channel)" :
                             "'%s' needs %ld lists of equal length",
                     name->s_name, nch, nch);
            object_free(ref);
            return 0;
        }
        len = n;
    }
    if (len <= 0 || len > JM_MAX_BUF_LEN) {
        snprintf(err, errlen, "length %ld is outside 1..%ld", len, (long)JM_MAX_BUF_LEN);
        object_free(ref);
        return 0;
    }

    /* copy out first: no Joy allocation happens here, so the Index values hold */
    double* tmp = (double*)sysmem_newptr(len * nch * sizeof(double));
    if (!tmp) {
        snprintf(err, errlen, "memory");
        object_free(ref);
        return 0;
    }
    st = env->stck;
    for (long c = 0; c < nch; c++, st = nextnode1(st))
        jm_numbers_read(env, st, tmp + (nch - 1 - c) * len, len);

    if ((long)buffer_getframecount(b) != len) {
        t_atom a;
        atom_setlong(&a, len);
        object_method_typed(b, gensym("sizeinsamps"), 1, &a, NULL);
    }
    float* s = buffer_locksamples(b);
    long frames = s ? (long)buffer_getframecount(b) : 0;
    if (!s || frames != len || (long)buffer_getchannelcount(b) != nch) {
        if (s)
            buffer_unlocksamples(b);
        snprintf(err, errlen, "could not resize '%s' to %ld frames", name->s_name, len);
        sysmem_freeptr(tmp);
        object_free(ref);
        return 0;
    }
    for (long ch = 0; ch < nch; ch++)
        for (long f = 0; f < len; f++)
            s[f * nch + ch] = (float)tmp[ch * len + f];
    buffer_unlocksamples(b);
    buffer_setdirty(b);
    sysmem_freeptr(tmp);
    object_free(ref);

    for (long c = 0; c < nch; c++)
        env->stck = nextnode1(env->stck);
    return 1;
}

/* ---------- the words ---------- */

/* The name on top of the stack: a string, a word or [word]; fails otherwise. */
static t_symbol* jm_pop_name(pEnv env, const char* word)
{
    if (!env->stck)
        jm_fail(env, "%s needs a name on the stack", word);
    Index x = env->stck;
    if (nodetype(x) == LIST_ && nodevalue(x).lis && !nextnode1(nodevalue(x).lis))
        x = nodevalue(x).lis;
    int t = nodetype(x);
    t_symbol* s = t == STRING_ ? gensym(GETSTRING(x))
                : t == USR_    ? gensym(vec_at(env->symtab, nodevalue(x).ent).name)
                : t == ANON_FUNCT_ ? gensym(procname(env, nodevalue(x).proc, 0)) /* [sin] */
                               : NULL;
    if (!s)
        jm_fail(env, "%s needs a name on top of the stack: \"name\" or [name]", word);
    env->stck = nextnode1(env->stck);
    return s;
}

static void jm_queue_top(pEnv env, t_symbol* dest, const char* word)
{
    char err[128];
    if (!env->stck)
        jm_fail(env, "%s needs a value on the stack", word);
    jm_msg* m = jm_msg_new(env, env->stck, dest, err, sizeof err);
    if (!m)
        jm_fail(env, "%s needs %s", word, err);
    env->stck = nextnode1(env->stck);
    jm_enqueue(jm_host_of(env), m);
}

static void jm_out_(pEnv env)
{
    jm_queue_top(env, NULL, "out");
}

static void jm_send_(pEnv env)
{
    if (!env->stck || !nextnode1(env->stck))
        jm_fail(env, "send needs a value and a name");
    t_symbol* dest = jm_pop_name(env, "send");
    jm_queue_top(env, dest, "send");
}

static void jm_post_(pEnv env)
{
    char err[128];
    if (!env->stck)
        jm_fail(env, "post needs a value on the stack");
    jm_msg* m = jm_msg_new(env, env->stck, NULL, err, sizeof err);
    if (!m)
        jm_fail(env, "post needs %s", err);
    env->stck = nextnode1(env->stck);

    long textsize = 0;
    char* text = NULL;
    t_atom* all = (t_atom*)sysmem_newptr((m->argc + 1) * sizeof(t_atom));
    long n = 0;
    if (all) {
        if (m->sel != gensym("int") && m->sel != gensym("float") && m->sel != gensym("list"))
            atom_setsym(all + n++, m->sel);
        for (long i = 0; i < m->argc; i++)
            all[n++] = m->argv[i];
        atom_gettext(n, all, &textsize, &text, OBEX_UTIL_ATOM_GETTEXT_SYM_NO_QUOTE);
        sysmem_freeptr(all);
    }
    object_post(jm_host_of(env)->owner, "%s", text ? text : "");
    if (text)
        sysmem_freeptr(text);
    sysmem_freeptr(m);
}

static void jm_getbuf_(pEnv env)
{
    char err[256];
    t_symbol* name = jm_pop_name(env, "getbuf");
    if (!jm_getbuf(jm_host_of(env)->owner, env, name, err, sizeof err))
        jm_fail(env, "getbuf: %s", err);
}

static void jm_putbuf_(pEnv env)
{
    char err[256];
    t_symbol* name = jm_pop_name(env, "putbuf");
    if (!jm_putbuf(jm_host_of(env)->owner, env, name, err, sizeof err))
        jm_fail(env, "putbuf: %s", err);
}

static void jm_graph_(pEnv env)
{
    char err[256];
    jm_host* h = jm_host_of(env);
    int t = env->stck ? nodetype(env->stck) : 0;
    if (t != STRING_ && t != LIST_)
        jm_fail(env, "graph needs an expression on top of the stack: \"expr\" or [expr]");
    char* expr = t == STRING_ ? strdup(GETSTRING(env->stck)) : jm_list_text(env, env->stck);
    if (!expr)
        jm_fail(env, t == STRING_ ? "graph: memory" : "graph: the quotation must hold numbers and words");
    env->stck = nextnode1(env->stck);
    int ok = h->graph(h->owner, expr, err, sizeof err);
    char where[216] = "";
    if (!ok) /* the text helps most when Joy generated it */
        snprintf(where, sizeof where, strlen(expr) > 200 ? " in: %.200s..." : " in: %s", expr);
    free(expr);
    if (!ok)
        jm_fail(env, "graph: %s%s", err, where);
}

/* Add the words to ctx; graph only when the host has a graph. */
static void jm_add_words(JoyContext* ctx, jm_host* h)
{
    joy_add_builtin(ctx, "out", jm_out_);
    joy_add_builtin(ctx, "send", jm_send_);
    joy_add_builtin(ctx, "post", jm_post_);
    joy_add_builtin(ctx, "getbuf", jm_getbuf_);
    joy_add_builtin(ctx, "putbuf", jm_putbuf_);
    if (h->graph)
        joy_add_builtin(ctx, "graph", jm_graph_);
    if (!jm_add_fill(ctx))
        object_error(h->owner, "could not define fill");
}

#endif /* JOY_MAX_WORDS_H */
