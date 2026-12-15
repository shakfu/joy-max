/*
 *  dsp_graph_max.h -- Max glue for libdsp, shared by [dsp_graph~] and [joy~].
 *
 *  - buffer~ tables for peek, wave and play;
 *  - a lock that lets param messages arrive on the scheduler thread while
 *    the main thread swaps graphs;
 *  - the definitions, expression and param values saved with the patcher.
 *
 *  Include after the Max headers and dsp_graph.h.
 */
#ifndef DSP_GRAPH_MAX_H
#define DSP_GRAPH_MAX_H

#include "ext_buffer.h"
#include "ext_critical.h"
#include "ext_dictionary.h"

/* keys in the box dictionary */
#define DGM_KEY_CODE    "joymax_code"
#define DGM_KEY_PARAMS  "joymax_params"

/* room for every def, header param and the expression */
#define DGM_TEXT_LEN \
    (DSP_MAX_FUNCTIONS * (DSP_FUNC_NAME_LEN + DSP_FUNC_BODY_LEN + 8) + \
     DSP_MAX_PARAMS * (DSP_PARAM_NAME_LEN + 40) + 8192)

typedef struct dgm_table {
    struct dgm_table* next;
    t_buffer_ref* ref;
    t_buffer_obj* locked;   /* audio thread: the buffer between lock and unlock */
} dgm_table;

typedef struct {
    dsp_table_host api;     /* given to dsp_compile_ex; must outlive its graphs */
    t_object* owner;
    dgm_table* tables;      /* main thread */
    t_critical lock;
} dgm_host;

/* ---------- buffer~ tables ---------- */

static void* dgm_acquire(void* host, const char* name)
{
    dgm_host* h = (dgm_host*)host;
    dgm_table* t = (dgm_table*)sysmem_newptrclear(sizeof *t);
    if (!t)
        return NULL;
    t->ref = buffer_ref_new(h->owner, gensym(name));
    if (!t->ref) {
        sysmem_freeptr(t);
        return NULL;
    }
    t->next = h->tables;
    h->tables = t;
    return t;
}

static void dgm_release(void* host, void* handle)
{
    dgm_host* h = (dgm_host*)host;
    for (dgm_table** p = &h->tables; *p; p = &(*p)->next)
        if (*p == handle) {
            *p = (*p)->next;
            break;
        }
    object_free(((dgm_table*)handle)->ref);
    sysmem_freeptr(handle);
}

static const float* dgm_lock(void* handle, long* frames, long* channels, double* sr)
{
    dgm_table* t = (dgm_table*)handle;
    t_buffer_obj* b = buffer_ref_getobject(t->ref);
    float* s = b ? buffer_locksamples(b) : NULL;
    if (!s)
        return NULL;
    t->locked = b;
    *frames = (long)buffer_getframecount(b);
    *channels = (long)buffer_getchannelcount(b);
    *sr = buffer_getsamplerate(b);
    return s;
}

static void dgm_unlock(void* handle)
{
    dgm_table* t = (dgm_table*)handle;
    buffer_unlocksamples(t->locked);
    t->locked = NULL;
}

static void dgm_init(dgm_host* h, t_object* owner)
{
    memset(h, 0, sizeof *h);
    h->api.host = h;
    h->api.acquire = dgm_acquire;
    h->api.release = dgm_release;
    h->api.lock = dgm_lock;
    h->api.unlock = dgm_unlock;
    h->owner = owner;
    critical_new(&h->lock);
}

/* After every graph is freed. */
static void dgm_free(dgm_host* h)
{
    critical_free(h->lock);
}

/* The object's notify method: a buffer~ that appears, goes or is renamed. */
static void dgm_notify(dgm_host* h, t_symbol* s, t_symbol* msg, void* sender, void* data)
{
    for (dgm_table* t = h->tables; t; t = t->next)
        buffer_ref_notify(t->ref, s, msg, sender, data);
}

/* ---------- graphs ---------- */

/*
 * Install graphs[0..n-1] into slots, keeping runtime param values. Main
 * thread. The lock covers only the exchange: a param set from the audio
 * thread (Scheduler in Audio Interrupt) never waits for a free.
 */
static void dgm_install(dgm_host* h, dsp_graph_slot* slots, dsp_graph** graphs, long n)
{
    for (long v = 0; v < n; v++) {
        critical_enter(h->lock);
        dsp_graph_inherit_params(graphs[v], dsp_slot_get(&slots[v]));
        dsp_graph* old = dsp_slot_exchange(&slots[v], graphs[v]);
        critical_exit(h->lock);
        dsp_slot_retire(&slots[v], old);
    }
}

/* Set a param in every slot; any thread. Returns 0 if no graph has it. */
static int dgm_set_param(dgm_host* h, dsp_graph_slot* slots, long n, const char* name, double v)
{
    int found = 0;
    critical_enter(h->lock);
    for (long i = 0; i < n; i++)
        found |= dsp_graph_set_param(dsp_slot_get(&slots[i]), name, v);
    critical_exit(h->lock);
    return found;
}

/* Reset one param (name) or all (NULL) in every slot; the default of slot 0 in *deflt. */
static int dgm_reset_param(dgm_host* h, dsp_graph_slot* slots, long n, const char* name,
                           double* deflt)
{
    int found = 0;
    critical_enter(h->lock);
    for (long i = 0; i < n; i++) {
        dsp_graph* g = dsp_slot_get(&slots[i]);
        if (name)
            found |= dsp_graph_reset_param(g, name, i == 0 ? deflt : NULL);
        else
            found |= dsp_graph_reset_params(g) > 0;
    }
    critical_exit(h->lock);
    return found;
}

/* ---------- saved state ---------- */

/*
 * Save the definitions and expr as one editor block, and the runtime value
 * of each param that a message set.
 */
static void dgm_save(t_dictionary* d, const dsp_func_table* ft, const char* expr, dsp_graph* g)
{
    char* text = (char*)sysmem_newptr(DGM_TEXT_LEN);
    if (!text)
        return;
    int n = dsp_func_table_text(ft, text, DGM_TEXT_LEN);
    if (n >= 0 && expr && expr[0])
        snprintf(text + n, DGM_TEXT_LEN - n, "%s\n", expr);
    if (n > 0 || (expr && expr[0]))
        dictionary_appendstring(d, gensym(DGM_KEY_CODE), text);
    sysmem_freeptr(text);

    if (!g)
        return;
    t_atom av[DSP_MAX_PARAMS * 2];
    long ac = 0;
    for (int i = 0; i < g->param_count; i++)
        if (g->params[i].user_set) {
            atom_setsym(av + ac++, gensym(g->params[i].name));
            atom_setfloat(av + ac++, atomic_load_explicit(&g->params[i].target,
                                                          memory_order_relaxed));
        }
    if (ac)
        dictionary_appendatoms(d, gensym(DGM_KEY_PARAMS), ac, av);
}

/* The box dictionary while the object is being created from a saved patcher. */
static t_dictionary* dgm_saved_dictionary(void)
{
    return (t_dictionary*)gensym("#D")->s_thing;
}

/* The saved editor block, or NULL. Valid while d is. */
static const char* dgm_saved_code(t_dictionary* d)
{
    const char* text = NULL;
    if (d && dictionary_getstring(d, gensym(DGM_KEY_CODE), &text) != MAX_ERR_NONE)
        text = NULL;
    return text;
}

/* Apply saved param values to every slot. */
static void dgm_restore_params(dgm_host* h, t_dictionary* d, dsp_graph_slot* slots, long n)
{
    long ac = 0;
    t_atom* av = NULL;
    if (!d || dictionary_getatoms(d, gensym(DGM_KEY_PARAMS), &ac, &av) != MAX_ERR_NONE)
        return;
    for (long i = 0; i + 1 < ac; i += 2)
        if (atom_gettype(av + i) == A_SYM)
            dgm_set_param(h, slots, n, atom_getsym(av + i)->s_name, atom_getfloat(av + i + 1));
}

/* ---------- pattr: getvalueof / setvalueof ---------- */

/* "name value ..." for every param of g. */
static t_max_err dgm_getvalueof(dsp_graph* g, long* ac, t_atom** av)
{
    char alloc;
    long n = g ? g->param_count * 2 : 0;
    if (!ac || !av)
        return MAX_ERR_NONE;
    if (atom_alloc_array(n ? n : 1, ac, av, &alloc))
        return MAX_ERR_OUT_OF_MEM;
    for (int i = 0; g && i < g->param_count; i++) {
        atom_setsym(*av + 2 * i, gensym(g->params[i].name));
        atom_setfloat(*av + 2 * i + 1,
                      atomic_load_explicit(&g->params[i].target, memory_order_relaxed));
    }
    *ac = n;
    return MAX_ERR_NONE;
}

static t_max_err dgm_setvalueof(dgm_host* h, dsp_graph_slot* slots, long n, long ac, t_atom* av)
{
    for (long i = 0; i + 1 < ac; i += 2)
        if (atom_gettype(av + i) == A_SYM)
            dgm_set_param(h, slots, n, atom_getsym(av + i)->s_name, atom_getfloat(av + i + 1));
    return MAX_ERR_NONE;
}

#endif /* DSP_GRAPH_MAX_H */
