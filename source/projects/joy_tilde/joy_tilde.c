/*
 *  joy_tilde.c -- Joy language DSP external for Max/MSP
 *
 *  Joy's interpreter uses a GC-managed heap with per-operation
 *  allocation, making it fundamentally unsafe for audio threads.
 *  Instead, Joy evaluates on the message thread and produces a
 *  sample buffer. The audio callback reads from this buffer with
 *  no Joy calls.
 *
 *  Architecture:
 *    Message thread: Joy code runs here (perform, eval, bang)
 *      -> produces double* output buffers per channel
 *    Audio thread: perform64 reads from cached buffers
 *      -> zero allocation, zero interpretation, zero GC
 *
 *  The output buffer is a waveform that cycles continuously.
 *  Send new perform code or bang to recompute.
 *
 *  @lang (joy or dsp) says how perform and code read their text:
 *    perform <text>       -- joy: run Joy; the graph word compiles DSP, or the
 *                            values left on the stack loop as a buffer.
 *                            dsp: compile the text as a DSP graph.
 *    code <text>          -- editor block, read as perform reads it; in dsp,
 *                            def lines define and the rest compiles
 *    dsp <expr>           -- compile RPN expression to native DSP graph
 *    param <name> <value> -- set a named DSP graph param without recompiling
 *    param <name> default -- restore one param to its default
 *    params               -- list params: "param <name> <value>" on info outlet
 *    resetparams          -- set every param to its default, then list them
 *    getbuf <name>        -- push each buffer~ channel onto the Joy stack as a list
 *    putbuf <name>        -- pop one list per channel into a buffer~, resizing it
 *    stop                 -- silence (both modes)
 *
 *  Usage:
 *    [joy~ 1 1]                                  -- 1 in, 1 out
 *    perform 0.0 6.283185 512 vlinspace [sin] map -- sin wavetable (@lang joy)
 *    perform "440 sinosc 0.3 *" graph             -- DSP built by Joy (@lang joy)
 *    dsp 440 sinosc 0.3 *                         -- compiled sine osc
 *    dsp in1 0.5 *                                -- scale input signal
 *    stop                                         -- silence
 *
 *  Joy and the DSP compile run on the main thread; a message from another
 *  thread is deferred there. param is the exception: it sets the value at once.
 */

#include "ext.h"
#include "ext_obex.h"
#include "z_dsp.h"
#include "ext_buffer.h"

#include "joy/joy.h"
#include "joy_max_bridge.h"
#include "joy_max_files.h"
#include "joy_max_words.h"
#include "dsp_graph.h"
#include "dsp_graph_max.h"
#include "max_atoms_text.h"
#include "joy_lists.h"

#include <stdatomic.h>

#define JOY_TILDE_MAX_IO        8
#define JOY_TILDE_CODE_BUF      4096
#define JOY_TILDE_ERR_BUF       256
#define JOY_TILDE_MAX_BUF_LEN   JM_MAX_BUF_LEN /* samples per channel */

/* Joy and the graph swap are not thread-safe: run on the main thread */
#define JOY_ON_MAIN(fn, s, argc, argv)                                        \
    do {                                                                       \
        if (!systhread_ismainthread()) {                                       \
            defer_low(x, (method)(fn), (s), (short)(argc), (argv));            \
            return;                                                            \
        }                                                                      \
    } while (0)

/* ---------- object struct ---------- */

typedef struct _joy_tilde {
    t_pxobject  ob;
    JoyContext* ctx;
    jm_host     host;      /* Joy's I/O and the words that act on Max */

    long        num_inputs;
    long        num_outputs;
    double      sample_rate;
    long        vector_size;

    char        perform_code[JOY_TILDE_CODE_BUF];
    char        graph_code[JOY_TILDE_CODE_BUF]; /* the live graph's expression */
    int         graphed;                       /* the graph word ran in this perform */
    atomic_int  has_perform;                   /* read by perform64 */

    /*
     * Double-buffered output: Joy writes to back buffer on message thread,
     * then atomically swaps. Audio thread reads from front buffer.
     */
    double*     out_buf[2][JOY_TILDE_MAX_IO]; /* [buf_index][channel] */
    long        out_len[2];                    /* samples per channel */
    atomic_int  active_buf;                    /* which buffer audio reads */
    atomic_uint buf_epoch;                     /* odd while perform64 reads a buffer */
    atomic_int  phase_reset;                   /* set by a swap; perform64 restarts at 0 */
    long        phase;                         /* playback position (audio thread) */

    /* DSP graph mode: compiled expression graph for real-time processing */
    dsp_graph_slot slot;
    dsp_func_table funcs;
    dgm_host    dsp_host;  /* buffer~ tables, param lock */

    void*       info_outlet;
    long        verbose;
    long        timeout;   /* ms per eval; 0 = none */
    t_symbol*   stdlib;    /* none, ini or basic */
    t_symbol*   lang;      /* joy or dsp: how perform and code read text */
    long        embed;     /* save the DSP graph's code and params */
    char        patcher_dir[MAX_PATH_CHARS]; /* in the include search */

    char        last_error[JOY_TILDE_ERR_BUF];
} t_joy_tilde;

/* ---------- forward declarations ---------- */

static void* joy_tilde_new(t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_free(t_joy_tilde* x);
static t_max_err joy_tilde_timeout_set(t_joy_tilde* x, void* attr, long argc, t_atom* argv);
static t_max_err joy_tilde_stdlib_set(t_joy_tilde* x, void* attr, long argc, t_atom* argv);
static void  joy_tilde_assist(t_joy_tilde* x, void* b, long m, long a, char* s);
static void  joy_tilde_dsp64(t_joy_tilde* x, t_object* dsp64, short* count,
                              double samplerate, long maxvectorsize, long flags);
static void  joy_tilde_perform64(t_joy_tilde* x, t_object* dsp64,
                                  double** ins, long numins,
                                  double** outs, long numouts,
                                  long sampleframes, long flags, void* userparam);
static void  joy_tilde_anything(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_dsp_msg(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_bang(t_joy_tilde* x);
static void  joy_tilde_stop(t_joy_tilde* x);
static void  joy_tilde_param(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_params(t_joy_tilde* x);
static void  joy_tilde_resetparams(t_joy_tilde* x);
static void  joy_tilde_clear(t_joy_tilde* x);
static void  joy_tilde_status(t_joy_tilde* x);
static void  joy_tilde_def(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_code(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv);
static void  joy_tilde_perform_text(t_joy_tilde* x, const char* text);
static void  joy_tilde_undef(t_joy_tilde* x, t_symbol* s);
static void  joy_tilde_cleardef(t_joy_tilde* x);
static void  joy_tilde_load(t_joy_tilde* x, t_symbol* s);
static void  joy_tilde_load_file(t_joy_tilde* x, const char* filename);
static void  joy_tilde_getbuf(t_joy_tilde* x, t_symbol* name);
static void  joy_tilde_putbuf(t_joy_tilde* x, t_symbol* name);
static void  joy_tilde_stdlib_load(t_joy_tilde* x, t_symbol* level);
static void  joy_tilde_notify(t_joy_tilde* x, t_symbol* s, t_symbol* msg, void* sender, void* data);
static void  joy_tilde_appendtodictionary(t_joy_tilde* x, t_dictionary* d);
static t_max_err joy_tilde_getvalueof(t_joy_tilde* x, long* ac, t_atom** av);
static t_max_err joy_tilde_setvalueof(t_joy_tilde* x, long ac, t_atom* av);
static int   joy_tilde_graph_word(t_object* owner, const char* expr, char* err, size_t errlen);
static int   joy_tilde_try_dsp(t_joy_tilde* x, const char* text, char* err);
static void  joy_tilde_eval(t_joy_tilde* x, const char* code);

/* I/O callbacks */
static void  tilde_io_write_char(void* user_data, int ch);
static void  tilde_io_write_string(void* user_data, const char* s);
static void  tilde_io_on_error(void* user_data, JoyResult result,
                                const char* message, const char* file,
                                int line, int column);

/* helpers */
static void  joy_tilde_init_context(t_joy_tilde* x);
static void  joy_tilde_eval_perform(t_joy_tilde* x, const char* code);
static long  joy_tilde_read_stack_to_buffers(t_joy_tilde* x, int buf_idx);
static t_max_err joy_tilde_gettext(long argc, t_atom* argv, long* textsize, char** text);
static long  joy_tilde_read_list_to_buffer(pEnv env, Index list,
                                            double* buf, long max_len);

/* ---------- class pointer ---------- */

static void* joy_tilde_class;

/* ---------- ext_main ---------- */

void ext_main(void* r)
{
    t_class* c = class_new("joy~",
                           (method)joy_tilde_new,
                           (method)joy_tilde_free,
                           (long)sizeof(t_joy_tilde),
                           0L, A_GIMME, 0);

    class_addmethod(c, (method)joy_tilde_dsp64,    "dsp64",    A_CANT, 0);
    class_addmethod(c, (method)joy_tilde_anything,  "anything", A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_anything,  "list",     A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_dsp_msg,  "dsp",      A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_bang,      "bang",     0);
    class_addmethod(c, (method)joy_tilde_stop,      "stop",     0);
    class_addmethod(c, (method)joy_tilde_param,     "param",    A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_params,    "params",   0);
    class_addmethod(c, (method)joy_tilde_resetparams, "resetparams", 0);
    class_addmethod(c, (method)joy_tilde_clear,     "clear",    0);
    class_addmethod(c, (method)joy_tilde_status,    "status",   0);
    class_addmethod(c, (method)joy_tilde_def,       "def",      A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_code,      "code",     A_GIMME, 0);
    class_addmethod(c, (method)joy_tilde_undef,     "undef",    A_SYM, 0);
    class_addmethod(c, (method)joy_tilde_cleardef,  "cleardef", 0);
    class_addmethod(c, (method)joy_tilde_load,      "load",     A_SYM, 0);
    class_addmethod(c, (method)joy_tilde_getbuf,    "getbuf",   A_SYM, 0);
    class_addmethod(c, (method)joy_tilde_putbuf,    "putbuf",   A_SYM, 0);
    class_addmethod(c, (method)joy_tilde_notify,    "notify",   A_CANT, 0);
    class_addmethod(c, (method)joy_tilde_appendtodictionary, "appendtodictionary", A_CANT, 0);
    class_addmethod(c, (method)joy_tilde_getvalueof, "getvalueof", A_CANT, 0);
    class_addmethod(c, (method)joy_tilde_setvalueof, "setvalueof", A_CANT, 0);
    class_addmethod(c, (method)joy_tilde_assist,    "assist",   A_CANT, 0);

    CLASS_ATTR_LONG(c, "verbose", 0, t_joy_tilde, verbose);
    CLASS_ATTR_STYLE_LABEL(c, "verbose", 0, "onoff", "Verbose Mode");

    CLASS_ATTR_LONG(c, "timeout", 0, t_joy_tilde, timeout);
    CLASS_ATTR_ACCESSORS(c, "timeout", NULL, joy_tilde_timeout_set);
    CLASS_ATTR_FILTER_MIN(c, "timeout", 0);
    CLASS_ATTR_LABEL(c, "timeout", 0, "Time Limit (ms)");

    CLASS_ATTR_SYM(c, "stdlib", 0, t_joy_tilde, stdlib);
    CLASS_ATTR_ACCESSORS(c, "stdlib", NULL, joy_tilde_stdlib_set);
    CLASS_ATTR_ENUM(c, "stdlib", 0, "none ini basic");
    CLASS_ATTR_LABEL(c, "stdlib", 0, "Joy Library");

    CLASS_ATTR_SYM(c, "lang", 0, t_joy_tilde, lang);
    CLASS_ATTR_ENUM(c, "lang", 0, "joy dsp");
    CLASS_ATTR_LABEL(c, "lang", 0, "perform/code Language");
    CLASS_ATTR_DEFAULT_SAVE(c, "lang", 0, "joy");

    CLASS_ATTR_LONG(c, "embed", 0, t_joy_tilde, embed);
    CLASS_ATTR_STYLE_LABEL(c, "embed", 0, "onoff", "Save DSP Code With Patcher");
    CLASS_ATTR_DEFAULT_SAVE(c, "embed", 0, "0");

    class_dspinit(c);
    class_register(CLASS_BOX, c);
    joy_tilde_class = c;
}

/* ---------- constructor / destructor ---------- */

static void* joy_tilde_new(t_symbol* s, long argc, t_atom* argv)
{
    t_joy_tilde* x = (t_joy_tilde*)object_alloc(joy_tilde_class);
    if (!x)
        return NULL;

    x->num_inputs  = 1;
    x->num_outputs = 1;
    x->verbose     = 0;
    x->timeout     = JOY_DEFAULT_TIMEOUT_MS;
    x->stdlib      = gensym("none");
    x->lang        = gensym("joy");
    x->embed       = 0;
    strcpy(x->patcher_dir, ".");

    long npos = attr_args_offset((short)argc, argv);
    attr_args_process(x, (short)argc, argv);

    if (npos >= 1 && atom_gettype(argv) == A_LONG)
        x->num_inputs = CLAMP(atom_getlong(argv), 1, JOY_TILDE_MAX_IO);
    if (npos >= 2 && atom_gettype(argv + 1) == A_LONG)
        x->num_outputs = CLAMP(atom_getlong(argv + 1), 1, JOY_TILDE_MAX_IO);

    /* create DSP inlets (first inlet is automatic) */
    dsp_setup((t_pxobject*)x, (short)x->num_inputs);

    /* info outlet (non-signal, rightmost) */
    x->info_outlet = outlet_new((t_object*)x, NULL);
    jm_host_init(&x->host, (t_object*)x, x->info_outlet, joy_tilde_graph_word);
    dgm_init(&x->dsp_host, (t_object*)x);

    /* signal outlets (right to left) */
    for (long i = 0; i < x->num_outputs; i++)
        outlet_new((t_object*)x, "signal");

    x->perform_code[0] = '\0';
    x->graph_code[0]   = '\0';
    atomic_store(&x->has_perform, 0);
    x->sample_rate     = sys_getsr() > 0 ? sys_getsr() : 44100.0;
    x->vector_size     = sys_getblksize() > 0 ? sys_getblksize() : 64;
    x->last_error[0]   = '\0';
    x->phase           = 0;
    atomic_store(&x->active_buf, 0);
    atomic_store(&x->buf_epoch, 0u);
    atomic_store(&x->phase_reset, 0);

    /* zero buffer pointers */
    for (int b = 0; b < 2; b++) {
        x->out_len[b] = 0;
        for (int ch = 0; ch < JOY_TILDE_MAX_IO; ch++)
            x->out_buf[b][ch] = NULL;
    }

    dsp_slot_init(&x->slot);
    dsp_func_table_init(&x->funcs);

    joy_tilde_init_context(x);

    /* optional 3rd arg: load a .dsp definitions file */
    if (npos >= 3 && atom_gettype(argv + 2) == A_SYM)
        joy_tilde_load_file(x, atom_getsym(argv + 2)->s_name);

    /* a saved patcher: DSP definitions, the graph's expression, param values */
    t_dictionary* d = dgm_saved_dictionary();
    const char* saved = dgm_saved_code(d);
    if (saved) {
        char expr[JOY_TILDE_CODE_BUF], err[JOY_TILDE_ERR_BUF];
        if (dsp_code_split(&x->funcs, saved, expr, JOY_TILDE_CODE_BUF, err, JOY_TILDE_ERR_BUF) < 0)
            object_error((t_object*)x, "saved code: %s", err);
        else if (expr[0] && joy_tilde_try_dsp(x, expr, err))
            dgm_restore_params(&x->dsp_host, d, &x->slot, 1);
        else if (expr[0])
            object_error((t_object*)x, "saved code: %s", err);
    }

    return x;
}

static void joy_tilde_free(t_joy_tilde* x)
{
    dsp_free((t_pxobject*)x);
    dsp_slot_replace(&x->slot, NULL);
    dgm_free(&x->dsp_host);
    jm_host_clear(&x->host);
    if (x->ctx)
        joy_destroy(x->ctx);
    for (int b = 0; b < 2; b++)
        for (int ch = 0; ch < JOY_TILDE_MAX_IO; ch++)
            if (x->out_buf[b][ch])
                sysmem_freeptr(x->out_buf[b][ch]);
}

/* swap in a compiled graph, keeping runtime param values from the old one */
static void joy_tilde_install(t_joy_tilde* x, dsp_graph* g)
{
    dgm_install(&x->dsp_host, &x->slot, &g, 1);
}

/* Compile text with this object's functions and buffer~ tables. */
static dsp_graph* joy_tilde_compile(t_joy_tilde* x, const char* text, double sr, long vs,
                                    char* err)
{
    dsp_compile_options opts = { 0, 1, &x->dsp_host.api };
    return dsp_compile_ex(text, sr, vs, &x->funcs, &opts, err, DSP_ERR_BUF);
}

/* ---------- assist ---------- */

static void joy_tilde_assist(t_joy_tilde* x, void* b, long m, long a, char* s)
{
    if (m == ASSIST_INLET) {
        if (a == 0)
            sprintf(s, "(signal) Input %ld / Joy messages", a + 1);
        else
            sprintf(s, "(signal) Input %ld", a + 1);
    } else {
        if (a < x->num_outputs)
            sprintf(s, "(signal) Output %ld", a + 1);
        else
            sprintf(s, "Info/status");
    }
}

/* ---------- DSP ---------- */

static void joy_tilde_dsp64(t_joy_tilde* x, t_object* dsp64, short* count,
                             double samplerate, long maxvectorsize, long flags)
{
    x->sample_rate = samplerate;
    x->vector_size = maxvectorsize;
    x->phase       = 0;

    /* recompile DSP graph if active (sample rate or vector size may have changed) */
    if (dsp_slot_get(&x->slot) && x->graph_code[0]) {
        char dsp_err[DSP_ERR_BUF];
        dsp_graph* new_graph = joy_tilde_compile(x, x->graph_code, samplerate,
                                                 maxvectorsize, dsp_err);
        if (new_graph) {
            joy_tilde_install(x, new_graph);
        } else {
            object_error((t_object*)x, "DSP recompile failed: %s", dsp_err);
        }
    }

    if (x->verbose)
        object_post((t_object*)x, "dsp64 sr=%.0f vs=%ld in=%ld out=%ld",
                    samplerate, maxvectorsize, x->num_inputs, x->num_outputs);

    object_method(dsp64, gensym("dsp_add64"), x, joy_tilde_perform64, 0, NULL);
}

/*
 * perform64 -- audio thread callback.
 *
 * Zero Joy calls. Just reads from the pre-computed output buffer,
 * cycling through it. The buffer was computed on the message thread.
 */
static void joy_tilde_perform64(t_joy_tilde* x, t_object* dsp64,
                                 double** ins, long numins,
                                 double** outs, long numouts,
                                 long sampleframes, long flags, void* userparam)
{
    (void)dsp64;
    (void)flags;
    (void)userparam;

    /* DSP graph mode: pull through compiled graph */
    if (dsp_slot_process(&x->slot, ins, numins, outs, numouts, sampleframes))
        return;

    (void)ins;
    (void)numins;

    atomic_fetch_add(&x->buf_epoch, 1u);       /* odd: reading a buffer */
    int buf_idx = atomic_load(&x->active_buf);
    long buf_len = x->out_len[buf_idx];

    if (!atomic_load(&x->has_perform) || buf_len <= 0) {
        for (long ch = 0; ch < numouts; ch++)
            memset(outs[ch], 0, sampleframes * sizeof(double));
        atomic_fetch_add(&x->buf_epoch, 1u);
        return;
    }

    /* a block that started before a swap stores a phase for the old length */
    long phase = x->phase;
    if (atomic_exchange(&x->phase_reset, 0) || phase >= buf_len)
        phase = 0;

    for (long ch = 0; ch < numouts; ch++) {
        double* src = x->out_buf[buf_idx][ch];
        if (!src) {
            memset(outs[ch], 0, sampleframes * sizeof(double));
            continue;
        }

        long p = phase;
        for (long i = 0; i < sampleframes; i++) {
            outs[ch][i] = src[p];
            if (++p >= buf_len)
                p = 0;
        }
    }

    /* advance phase (wrap around buffer length) */
    phase = (phase + sampleframes) % buf_len;
    x->phase = phase;
    atomic_fetch_add(&x->buf_epoch, 1u);       /* even: done */
}

/* ---------- message handlers ---------- */

static void joy_tilde_anything(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv)
{
    if (s == gensym(""))
        return;
    JOY_ON_MAIN(joy_tilde_anything, s, argc, argv);

    if (!x->ctx) {
        object_error((t_object*)x, "no interpreter context");
        return;
    }

    /* check for "perform" message */
    if (s == gensym("perform")) {
        if (argc < 1) {
            object_error((t_object*)x, "perform requires code");
            return;
        }

        /* convert atoms to text */
        long textsize = 0;
        char* text = NULL;
        t_max_err err = joy_tilde_gettext(argc, argv, &textsize, &text);
        if (err != MAX_ERR_NONE || !textsize || !text) {
            object_error((t_object*)x, "failed to convert atoms to text");
            if (text)
                sysmem_freeptr(text);
            return;
        }

        joy_tilde_perform_text(x, text);
        sysmem_freeptr(text);
        return;
    }

    /* otherwise, evaluate as arbitrary Joy code (stays on stack) */
    t_atom atoms[JOY_TILDE_CODE_BUF / 4];
    int offset = 0;

    if (s != gensym("list")) {
        atom_setsym(atoms, s);
        offset = 1;
    }

    long max_atoms = (long)(JOY_TILDE_CODE_BUF / 4) - offset;
    long copy = argc < max_atoms ? argc : max_atoms;
    for (long i = 0; i < copy; i++)
        atoms[i + offset] = argv[i];

    long total = copy + offset;
    long textsize = 0;
    char* text = NULL;
    t_max_err err = joy_tilde_gettext(total, atoms, &textsize, &text);
    if (err != MAX_ERR_NONE || !textsize || !text) {
        object_error((t_object*)x, "failed to convert atoms to text");
        if (text)
            sysmem_freeptr(text);
        return;
    }

    size_t len = strlen(text);
    if (len + 3 > JOY_TILDE_CODE_BUF) {
        object_error((t_object*)x, "code too long");
        sysmem_freeptr(text);
        return;
    }

    char code[JOY_TILDE_CODE_BUF];
    memcpy(code, text, len);
    code[len]     = ' ';
    code[len + 1] = '.';
    code[len + 2] = '\0';
    sysmem_freeptr(text);

    if (x->verbose)
        object_post((t_object*)x, "eval: %s", code);

    joy_tilde_eval(x, code);
}

/* Run Joy code, then send what out and send queued. */
static void joy_tilde_eval(t_joy_tilde* x, const char* code)
{
    jm_patcher_dir((t_object*)x, x->patcher_dir);
    joy_eval_keep(x->ctx, code);
    jm_flush(&x->host);
}

static void joy_tilde_bang(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_bang, NULL, 0, NULL);
    if (x->perform_code[0] == '\0') {
        object_error((t_object*)x, "no perform code set");
        return;
    }

    /* a DSP graph is continuous: bang re-runs only Joy perform code */
    if (x->lang == gensym("dsp"))
        return;

    joy_tilde_eval_perform(x, x->perform_code);
}

/*
 * dsp message -- compile an RPN expression to a native DSP graph.
 *
 * This is NOT Joy: see the DSP Expression Language in README.md. The
 * compiled graph runs in the audio thread with zero allocation.
 */
static void joy_tilde_dsp_msg(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv)
{
    JOY_ON_MAIN(joy_tilde_dsp_msg, s, argc, argv);

    if (argc < 1) {
        object_error((t_object*)x, "dsp requires an expression");
        return;
    }

    long textsize = 0;
    char* text = NULL;
    t_max_err err = joy_tilde_gettext(argc, argv, &textsize, &text);
    if (err != MAX_ERR_NONE || !textsize || !text) {
        object_error((t_object*)x, "failed to convert atoms to text");
        if (text)
            sysmem_freeptr(text);
        return;
    }

    char dsp_err[DSP_ERR_BUF];
    if (!joy_tilde_try_dsp(x, text, dsp_err))
        object_error((t_object*)x, "dsp compile error: %s", dsp_err);
    sysmem_freeptr(text);
}

static void joy_tilde_stop(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_stop, NULL, 0, NULL);
    joy_tilde_install(x, NULL);
    atomic_store(&x->has_perform, 0);
    x->perform_code[0] = '\0';
    x->graph_code[0] = '\0';
    atomic_store(&x->phase_reset, 1);
    if (x->verbose)
        object_post((t_object*)x, "stopped (output silence)");
}

/* param <name> <value> -- set a named param on the live DSP graph, from any thread */
static void joy_tilde_param(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv)
{
    long t1 = argc == 2 ? atom_gettype(argv + 1) : A_NOTHING;
    int is_default = t1 == A_SYM && atom_getsym(argv + 1) == gensym("default");
    if (argc != 2 || atom_gettype(argv) != A_SYM ||
        (t1 != A_FLOAT && t1 != A_LONG && !is_default)) {
        object_error((t_object*)x, "param expects <name> <value> or <name> default");
        return;
    }
    const char* name = atom_getsym(argv)->s_name;
    if (is_default) {
        /* report the restored value so UI objects can follow, as resetparams does */
        JOY_ON_MAIN(joy_tilde_param, s, argc, argv);
        double v;
        if (!dgm_reset_param(&x->dsp_host, &x->slot, 1, name, &v)) {
            object_error((t_object*)x, "param '%s' not found", name);
            return;
        }
        t_atom av[2];
        atom_setsym(av, gensym(name));
        atom_setfloat(av + 1, v);
        outlet_anything(x->info_outlet, gensym("param"), 2, av);
        return;
    }
    if (!dgm_set_param(&x->dsp_host, &x->slot, 1, name, atom_getfloat(argv + 1)))
        object_error((t_object*)x, "param '%s' not found", name);
}

/* params -- post each param and send "param <name> <value>" out the info outlet */
static void joy_tilde_params(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_params, NULL, 0, NULL);
    dsp_graph* g = dsp_slot_get(&x->slot);
    if (!g || g->param_count == 0) {
        object_post((t_object*)x, "no params");
        return;
    }
    for (int i = 0; i < g->param_count; i++) {
        double v = atomic_load_explicit(&g->params[i].target, memory_order_relaxed);
        object_post((t_object*)x, "param %s %g", g->params[i].name, v);
        t_atom av[2];
        atom_setsym(av, gensym(g->params[i].name));
        atom_setfloat(av + 1, v);
        outlet_anything(x->info_outlet, gensym("param"), 2, av);
    }
}

static void joy_tilde_clear(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_clear, NULL, 0, NULL);
    if (x->ctx)
        joy_stack_clear(x->ctx);
    if (x->verbose)
        object_post((t_object*)x, "stack cleared");
}

/* resetparams -- defaults back, then report them so UI objects can follow */
static void joy_tilde_resetparams(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_resetparams, NULL, 0, NULL);
    dgm_reset_param(&x->dsp_host, &x->slot, 1, NULL, NULL);
    joy_tilde_params(x);
}

static void joy_tilde_status(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_status, NULL, 0, NULL);
    int buf_idx = atomic_load(&x->active_buf);
    object_post((t_object*)x,
        "joy~ status: sr=%.0f vs=%ld in=%ld out=%ld buf=%ld lang=%s mode=%s perform=%s funcs=%d header_params=%d",
        x->sample_rate, x->vector_size, x->num_inputs, x->num_outputs,
        x->out_len[buf_idx], x->lang->s_name,
        dsp_slot_get(&x->slot) ? "dsp-graph" : "buffer",
        atomic_load(&x->has_perform) ? "active" : "(none)",
        x->funcs.count, x->funcs.param_count);

    if (x->ctx) {
        object_post((t_object*)x,
            "joy~ memory: used=%zu max=%zu gc=%zu",
            joy_memory_used(x->ctx), joy_memory_max(x->ctx), joy_gc_count(x->ctx));
    }

    t_atom atoms[4];
    atom_setfloat(atoms + 0, (float)x->sample_rate);
    atom_setlong(atoms + 1, x->vector_size);
    atom_setlong(atoms + 2, x->num_inputs);
    atom_setlong(atoms + 3, x->num_outputs);
    outlet_anything(x->info_outlet, gensym("status"), 4, atoms);
}

/* ---------- DSP graph and perform ---------- */

/* Compiles `text` as DSP and installs it; 0 with `err` set on failure. */
static int joy_tilde_try_dsp(t_joy_tilde* x, const char* text, char* err)
{
    dsp_graph* new_graph = joy_tilde_compile(x, text, x->sample_rate, x->vector_size, err);
    if (!new_graph)
        return 0;
    joy_tilde_install(x, new_graph);
    strncpy(x->graph_code, text, JOY_TILDE_CODE_BUF - 1);
    x->graph_code[JOY_TILDE_CODE_BUF - 1] = '\0';
    atomic_store(&x->has_perform, 1);
    if (x->verbose)
        object_post((t_object*)x, "DSP graph (%d nodes)", new_graph->node_count);
    return 1;
}

/* The graph word: compile a string that Joy built. */
static int joy_tilde_graph_word(t_object* owner, const char* expr, char* err, size_t errlen)
{
    t_joy_tilde* x = (t_joy_tilde*)owner;
    char dsp_err[DSP_ERR_BUF];
    if (!joy_tilde_try_dsp(x, expr, dsp_err)) {
        snprintf(err, errlen, "%s", dsp_err);
        return 0;
    }
    x->graphed = 1;
    return 1;
}

static void joy_tilde_save_perform(t_joy_tilde* x, const char* text)
{
    strncpy(x->perform_code, text, JOY_TILDE_CODE_BUF - 1);
    x->perform_code[JOY_TILDE_CODE_BUF - 1] = '\0';
}

/* perform: Joy or DSP by @lang. Each reports its own errors; neither falls back. */
static void joy_tilde_perform_text(t_joy_tilde* x, const char* text)
{
    joy_tilde_save_perform(x, text); /* for bang */
    if (x->lang == gensym("dsp")) {
        char dsp_err[DSP_ERR_BUF];
        if (!joy_tilde_try_dsp(x, text, dsp_err))
            object_error((t_object*)x, "perform: %s", dsp_err);
    } else {
        joy_tilde_eval_perform(x, text);
    }
}

/* An editor block, read as perform reads it. With @lang dsp, def lines define DSP functions. */
static void joy_tilde_code(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv)
{
    JOY_ON_MAIN(joy_tilde_code, s, argc, argv);
    if (!x->ctx) {
        object_error((t_object*)x, "no interpreter context");
        return;
    }
    char* owned = NULL;
    const char* text;
    if (argc == 1 && atom_gettype(argv) == A_SYM) {
        text = atom_getsym(argv)->s_name;
    } else {
        long textsize = 0;
        if (joy_tilde_gettext(argc, argv, &textsize, &owned) != MAX_ERR_NONE || !owned) {
            object_error((t_object*)x, "code: failed to convert message to text");
            if (owned) sysmem_freeptr(owned);
            return;
        }
        text = owned;
    }

    if (x->lang != gensym("dsp")) {
        /* Joy gets the raw block: '#' may be inside a string */
        joy_tilde_perform_text(x, text);
    } else {
        char expr[JOY_TILDE_CODE_BUF], err[JOY_TILDE_ERR_BUF];
        int n = dsp_code_split(&x->funcs, text, expr, JOY_TILDE_CODE_BUF, err, JOY_TILDE_ERR_BUF);
        if (n < 0) {
            object_error((t_object*)x, "code: %s", err);
        } else {
            if (n > 0 && x->verbose)
                object_post((t_object*)x, "defined %d function(s)", n);
            if (expr[0])
                joy_tilde_perform_text(x, expr);
        }
    }
    if (owned) sysmem_freeptr(owned);
}

static void joy_tilde_def(t_joy_tilde* x, t_symbol* s, long argc, t_atom* argv)
{
    JOY_ON_MAIN(joy_tilde_def, s, argc, argv);

    if (argc < 2) {
        object_error((t_object*)x, "def requires a name and body");
        return;
    }

    if (atom_gettype(argv) != A_SYM) {
        object_error((t_object*)x, "def: first argument must be a name");
        return;
    }
    const char* name = atom_getsym(argv)->s_name;

    long textsize = 0;
    char* text = NULL;
    t_max_err err = joy_tilde_gettext(argc - 1, argv + 1, &textsize, &text);
    if (err != MAX_ERR_NONE || !textsize || !text) {
        object_error((t_object*)x, "def: failed to convert body to text");
        if (text) sysmem_freeptr(text);
        return;
    }

    char def_err[JOY_TILDE_ERR_BUF];
    if (!dsp_func_define(&x->funcs, name, text, def_err, JOY_TILDE_ERR_BUF))
        object_error((t_object*)x, "def: %s", def_err);
    else if (x->verbose)
        object_post((t_object*)x, "defined '%s' = %s", name, text);

    sysmem_freeptr(text);
}

static void joy_tilde_undef(t_joy_tilde* x, t_symbol* s)
{
    JOY_ON_MAIN(joy_tilde_undef, s, 0, NULL);
    if (!dsp_func_undef(&x->funcs, s->s_name))
        object_error((t_object*)x, "undef: '%s' not found", s->s_name);
    else if (x->verbose)
        object_post((t_object*)x, "undefined '%s'", s->s_name);
}

static void joy_tilde_cleardef(t_joy_tilde* x)
{
    JOY_ON_MAIN(joy_tilde_cleardef, NULL, 0, NULL);
    dsp_func_clear(&x->funcs);
    if (x->verbose)
        object_post((t_object*)x, "all functions cleared");
}

/* ---------- I/O callbacks ---------- */

static void tilde_io_write_char(void* user_data, int ch)
{
    (void)user_data;
    (void)ch;
}

static void tilde_io_write_string(void* user_data, const char* s)
{
    (void)user_data;
    (void)s;
}

static void tilde_io_on_error(void* user_data, JoyResult result,
                               const char* message, const char* file,
                               int line, int column)
{
    t_joy_tilde* x = (t_joy_tilde*)user_data;
    char msg[1024];
    (void)file;

    jm_message(message, msg, sizeof msg);
    /* A warning does not change the result: not kept as last_error */
    if (result == JOY_WARNING) {
        object_warn((t_object*)x, "%s", msg);
        return;
    }
    object_error((t_object*)x, "[%d:%d] %s", line, column, msg);
    if (message)
        jm_message(message, x->last_error, JOY_TILDE_ERR_BUF);
}

/* ---------- context initialization ---------- */

static void joy_tilde_init_context(t_joy_tilde* x)
{
    x->host.io.read_char    = NULL;
    x->host.io.write_char   = tilde_io_write_char;
    x->host.io.write_string = tilde_io_write_string;
    x->host.io.on_error     = tilde_io_on_error;

    JoyConfig config;
    memset(&config, 0, sizeof(config));
    config.enable_autoput = 0;
    config.enable_echo    = 0;
    config.io             = &x->host.io;

    x->ctx = joy_create(&config);
    if (!x->ctx) {
        object_error((t_object*)x, "failed to create interpreter context");
        return;
    }
    jm_add_words(x->ctx, &x->host); /* before the library defines anything */

    pEnv env = joy_get_env(x->ctx);
    env->config.undeferror = 1;
    joy_set_time_limit(x->ctx, x->timeout);
    jm_search_init(x->ctx, x->patcher_dir);
    if (jm_load_stdlib(x->ctx, x->stdlib) != JOY_OK)
        object_error((t_object*)x, "cannot load @stdlib %s", x->stdlib->s_name);
}

/* An eval that runs longer stops with JOY_ERROR_TIMEOUT, so a loop cannot
 * hang Max. */
static t_max_err joy_tilde_timeout_set(t_joy_tilde* x, void* attr, long argc, t_atom* argv)
{
    (void)attr;
    if (argc && argv) {
        x->timeout = MAX(0, atom_getlong(argv));
        if (x->ctx)
            joy_set_time_limit(x->ctx, x->timeout);
    }
    return MAX_ERR_NONE;
}

/* A library loads into the running context; `none` takes effect only in a
 * new object. */
static t_max_err joy_tilde_stdlib_set(t_joy_tilde* x, void* attr, long argc, t_atom* argv)
{
    (void)attr;
    t_symbol* level = argc && argv ? atom_getsym(argv) : NULL;
    if (!jm_stdlib_valid(level)) {
        object_error((t_object*)x, "@stdlib takes none, ini or basic");
        return MAX_ERR_GENERIC;
    }
    x->stdlib = level;
    joy_tilde_stdlib_load(x, level);
    return MAX_ERR_NONE;
}

/* Load a library into the running context, on the main thread. */
static void joy_tilde_stdlib_load(t_joy_tilde* x, t_symbol* level)
{
    JOY_ON_MAIN(joy_tilde_stdlib_load, level, 0, NULL);
    if (x->ctx && jm_load_stdlib(x->ctx, level) != JOY_OK)
        object_error((t_object*)x, "cannot load @stdlib %s", level->s_name);
}

/* ---------- core: evaluate perform code ---------- */

/*
 * Evaluate Joy code on the message thread, read result into back buffer,
 * then atomically swap so the audio thread picks it up.
 *
 * The code runs with the current stack state. Input signals are NOT
 * available here (this runs on the message thread, not per-block).
 * Use Joy to generate waveforms, wavetables, or computed buffers.
 */
static void joy_tilde_eval_perform(t_joy_tilde* x, const char* code)
{
    if (!x->ctx)
        return;

    /* clear stack before evaluation so result is clean */
    pEnv env = joy_get_env(x->ctx);
    env->stck = 0;

    /* build terminated code string */
    char buf[JOY_TILDE_CODE_BUF];
    size_t len = strlen(code);
    if (len + 3 > sizeof(buf)) {
        object_error((t_object*)x, "code too long");
        return;
    }
    memcpy(buf, code, len);
    buf[len]     = ' ';
    buf[len + 1] = '.';
    buf[len + 2] = '\0';

    jm_patcher_dir((t_object*)x, x->patcher_dir);
    x->graphed = 0;
    JoyResult result = joy_eval_keep(x->ctx, buf);
    jm_flush(&x->host);
    if (result != JOY_OK) {
        object_error((t_object*)x, "evaluation failed: %s",
                     joy_result_string(result));
        return;
    }
    if (x->graphed)  /* the graph word built the output */
        return;

    /* determine which buffer to write (the inactive one) */
    int active = atomic_load(&x->active_buf);
    int back = 1 - active;

    /* read results from stack into back buffer */
    long n = joy_tilde_read_stack_to_buffers(x, back);
    if (n <= 0) {
        object_error((t_object*)x,
            "no vector/list output on stack (got 0 samples)");
        return;
    }

    /* buffer mode: the graph, if any, stops */
    joy_tilde_install(x, NULL);
    x->graph_code[0] = '\0';

    /* swap: audio thread will pick up the new buffer next block */
    atomic_store(&x->active_buf, back);
    atomic_store(&x->phase_reset, 1);
    atomic_store(&x->has_perform, 1);

    /* A block that loaded the old buffer may still be reading it, and the
     * next perform frees it. If the epoch is odd, wait for that block to end. */
    unsigned e = atomic_load(&x->buf_epoch);
    if (e & 1u)
        while (atomic_load(&x->buf_epoch) == e)
            ;

    if (x->verbose)
        object_post((t_object*)x, "buffer ready, %ld samples x %ld ch",
                    n, x->num_outputs);
}

/*
 * Read output channels from the Joy stack into the specified buffer set.
 * The top min(k, outputs) of k stack values fill outlets from the left, top
 * of stack rightmost, as dsp_graph_process does; other outlets are silent.
 * Every channel gets the same length, the longest list or vector (one vector
 * if all are scalars): perform64 reads each channel up to out_len.
 * Returns the number of samples per channel, or 0 on failure.
 */
static long joy_tilde_read_stack_to_buffers(t_joy_tilde* x, int buf_idx)
{
    pEnv env = joy_get_env(x->ctx);
    long nout = x->num_outputs;

    Index vals[JOY_TILDE_MAX_IO];          /* vals[0] = top of stack */
    long  lens[JOY_TILDE_MAX_IO];          /* 0 for a scalar */
    long  k = 0;
    for (Index st = env->stck; st && k < nout; st = nextnode1(st))
        vals[k++] = st;
    if (k == 0)
        return 0;

    /* pass 1: check types and find the common length; nothing changes yet */
    long len = 0;
    for (long i = 0; i < k; i++) {
        int typ = nodetype(vals[i]);
        long n = 0;
        if (typ == LIST_) {
            for (Index t = nodevalue(vals[i]).lis; t && n < JOY_TILDE_MAX_BUF_LEN; POP(t))
                n++;
            if (n == 0) {
                object_error((t_object*)x, "empty list on stack");
                return 0;
            }
        } else if (typ == VECTOR_) {
            VectorData* v = nodevalue(vals[i]).vec;
            if (!v || v->len <= 0) {
                object_error((t_object*)x, "empty vector on stack");
                return 0;
            }
            n = v->len < JOY_TILDE_MAX_BUF_LEN ? v->len : JOY_TILDE_MAX_BUF_LEN;
        } else if (typ != FLOAT_ && typ != INTEGER_) {
            object_error((t_object*)x,
                "unexpected type %d on stack (expected list/vector/number)", typ);
            return 0;
        }
        lens[i] = n;
        if (n > len)
            len = n;
    }
    if (len == 0)
        len = x->vector_size;

    /* pass 2: one zeroed buffer of len per outlet, then fill */
    for (long ch = 0; ch < nout; ch++) {
        if (x->out_buf[buf_idx][ch])
            sysmem_freeptr(x->out_buf[buf_idx][ch]);
        double* b = (double*)sysmem_newptr(len * sizeof(double));
        x->out_buf[buf_idx][ch] = b;
        if (!b) {
            object_error((t_object*)x, "allocation failed");
            return 0;
        }
        memset(b, 0, len * sizeof(double));
        if (ch >= k)
            continue;

        long i = k - 1 - ch;               /* the deepest value goes left */
        Index v = vals[i];
        int typ = nodetype(v);
        if (typ == LIST_) {
            joy_tilde_read_list_to_buffer(env, nodevalue(v).lis, b, lens[i]);
        } else if (typ == VECTOR_) {
            memcpy(b, nodevalue(v).vec->data, lens[i] * sizeof(double));
        } else {
            double val = typ == FLOAT_ ? nodevalue(v).dbl : (double)nodevalue(v).num;
            for (long j = 0; j < len; j++)
                b[j] = val;
        }
        if (lens[i] && lens[i] < len)
            object_post((t_object*)x,
                "channel %ld has %ld samples, padded to %ld with silence", ch + 1, lens[i], len);
    }

    for (long i = 0; i < k; i++)
        env->stck = nextnode1(env->stck);
    x->out_len[buf_idx] = len;
    return len;
}

/*
 * Atoms as Joy source (mat_text): floats keep every digit and a '.', so 1.0
 * stays a float. Free *text with sysmem_freeptr. *textsize is 0 when argc is 0.
 */
static t_max_err joy_tilde_gettext(long argc, t_atom* argv, long* textsize, char** text)
{
    *text = mat_text(argc, argv);
    *textsize = *text && **text ? (long)strlen(*text) + 1 : 0;
    return *text ? MAX_ERR_NONE : MAX_ERR_OUT_OF_MEM;
}

/*
 * Read a linked list of numeric nodes into a double buffer.
 * Returns the number of samples read.
 */
static long joy_tilde_read_list_to_buffer(pEnv env, Index list,
                                           double* buf, long max_len)
{
    long i = 0;
    Index node = list;
    while (node && i < max_len) {
        int typ = nodetype(node);
        if (typ == FLOAT_)
            buf[i] = nodevalue(node).dbl;
        else if (typ == INTEGER_)
            buf[i] = (double)nodevalue(node).num;
        else
            buf[i] = 0.0;
        i++;
        POP(node);
    }
    return i;
}

/* ---------- buffer~ access ---------- */

/* getbuf <name> -- as the getbuf word: push each channel as a list */
static void joy_tilde_getbuf(t_joy_tilde* x, t_symbol* name)
{
    JOY_ON_MAIN(joy_tilde_getbuf, name, 0, NULL);
    char err[256];
    if (x->ctx && !jm_getbuf((t_object*)x, joy_get_env(x->ctx), name, err, sizeof err))
        object_error((t_object*)x, "getbuf: %s", err);
}

/* putbuf <name> -- as the putbuf word: pop one list per channel into the buffer~ */
static void joy_tilde_putbuf(t_joy_tilde* x, t_symbol* name)
{
    JOY_ON_MAIN(joy_tilde_putbuf, name, 0, NULL);
    char err[256];
    if (x->ctx && !jm_putbuf((t_object*)x, joy_get_env(x->ctx), name, err, sizeof err))
        object_error((t_object*)x, "putbuf: %s", err);
}

/* ---------- file loading ---------- */

static void joy_tilde_load_file(t_joy_tilde* x, const char* filename)
{
    short path;
    char fullname[MAX_PATH_CHARS];
    t_fourcc type;

    strncpy(fullname, filename, MAX_PATH_CHARS - 1);
    fullname[MAX_PATH_CHARS - 1] = '\0';
    if (locatefile_extended(fullname, &path, &type, NULL, 0)) {
        object_error((t_object*)x, "file not found: %s", filename);
        return;
    }

    t_filehandle fh;
    if (path_opensysfile(fullname, path, &fh, READ_PERM)) {
        object_error((t_object*)x, "cannot open: %s", filename);
        return;
    }

    t_ptr_size size;
    sysfile_geteof(fh, &size);
    char* buf = sysmem_newptr(size + 1);
    if (!buf) {
        sysfile_close(fh);
        object_error((t_object*)x, "allocation failed for: %s", filename);
        return;
    }
    sysfile_read(fh, &size, buf);
    buf[size] = '\0';
    sysfile_close(fh);

    char err[JOY_TILDE_ERR_BUF];
    int n = dsp_func_load_text(&x->funcs, buf, err, JOY_TILDE_ERR_BUF);
    sysmem_freeptr(buf);

    if (n < 0)
        object_error((t_object*)x, "load error: %s", err);
    else
        object_post((t_object*)x, "loaded %d definitions from %s", n, filename);
}

static void joy_tilde_load(t_joy_tilde* x, t_symbol* s)
{
    JOY_ON_MAIN(joy_tilde_load, s, 0, NULL);
    joy_tilde_load_file(x, s->s_name);
}

/* ---------- Max integration ---------- */

static void joy_tilde_notify(t_joy_tilde* x, t_symbol* s, t_symbol* msg, void* sender, void* data)
{
    dgm_notify(&x->dsp_host, s, msg, sender, data);
}

/* Saves the DSP side only: Joy's own state is not saved (see joy_code @autorun) */
static void joy_tilde_appendtodictionary(t_joy_tilde* x, t_dictionary* d)
{
    dsp_graph* g = dsp_slot_get(&x->slot);
    if (x->embed)
        dgm_save(d, &x->funcs, g ? x->graph_code : NULL, g);
}

static t_max_err joy_tilde_getvalueof(t_joy_tilde* x, long* ac, t_atom** av)
{
    return dgm_getvalueof(dsp_slot_get(&x->slot), ac, av);
}

static t_max_err joy_tilde_setvalueof(t_joy_tilde* x, long ac, t_atom* av)
{
    return dgm_setvalueof(&x->dsp_host, &x->slot, 1, ac, av);
}
