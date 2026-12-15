/*
 *  dsp_graph.h -- Compiled DSP node graph for joy~
 *
 *  Compiles stack-based expressions ("440 sinosc 0.3 *") into a native
 *  C DSP node graph at message time. The audio thread pulls through
 *  the graph with zero allocation, zero interpretation, zero GC.
 *
 *  Self-contained: depends only on <math.h>, <string.h>, <stdlib.h>,
 *  <ctype.h>, <stdint.h>. Uses sysmem_newptr/sysmem_freeptr for
 *  allocation when available (Max environment).
 */

#ifndef DSP_GRAPH_H
#define DSP_GRAPH_H

#include <stdint.h>
#include <stdatomic.h>

#define DSP_MAX_INPUTS      6
#define DSP_MAX_NODES       256
#define DSP_MAX_OUTPUTS     8
#define DSP_MAX_FB_BUSES    4
#define DSP_ERR_BUF         256
#define DSP_MAX_FUNCTIONS   64
#define DSP_FUNC_NAME_LEN   64
#define DSP_FUNC_BODY_LEN   1024
#define DSP_MAX_CALL_DEPTH  8
#define DSP_MAX_PARAMS      32
#define DSP_PARAM_NAME_LEN  32
#define DSP_PARAM_SMOOTH_S  0.01    /* param smoothing time constant */

/* ---- node types ---- */

typedef enum {
    DSP_CONST,
    DSP_INPUT,
    /* binary math */
    DSP_ADD,
    DSP_SUB,
    DSP_MUL,
    DSP_DIV,
    DSP_POW,
    DSP_MIN,
    DSP_MAX_OP,
    DSP_MOD,
    /* comparison (binary, output 1.0 or 0.0) */
    DSP_GT,
    DSP_LT,
    DSP_GTE,
    DSP_LTE,
    DSP_EQ,
    DSP_NEQ,
    /* ternary math */
    DSP_CLIP,
    DSP_MIX,
    /* unary math */
    DSP_NEG,
    DSP_ABS,
    DSP_SIN,
    DSP_COS,
    DSP_TANH,
    DSP_EXP,
    DSP_LOG,
    DSP_SQRT,
    DSP_WRAP,
    DSP_FOLD,
    DSP_FLOOR,
    DSP_CEIL,
    DSP_ROUND,
    DSP_SIGN,
    DSP_DB2A,
    DSP_A2DB,
    DSP_MTOF,
    DSP_FTOM,
    DSP_TAN,
    DSP_ATAN,
    DSP_ATAN2,
    DSP_HYPOT,
    DSP_MS,
    /* named runtime parameter */
    DSP_PARAM,
    /* stateful generators */
    DSP_SINOSC,
    DSP_PHASOR,
    DSP_NOISE,
    DSP_PINK,
    DSP_DUST,
    DSP_TRI,
    DSP_SAW,
    DSP_PULSE,
    DSP_SAWBL,
    DSP_PULSEBL,
    DSP_SYNCPHASOR,
    DSP_IMPULSE,
    DSP_BROWN,
    /* envelope */
    DSP_DECAY,
    DSP_LINE,
    DSP_AR,
    DSP_ADSR,
    DSP_FOLLOW,
    /* filters */
    DSP_ONEPOLE,
    DSP_HP1,
    DSP_LAG,
    DSP_SLEW,
    DSP_SVFLP,
    DSP_SVFHP,
    DSP_SVFBP,
    DSP_SVFNOTCH,
    DSP_BIQUAD,
    DSP_PEQ,
    DSP_LOWSHELF,
    DSP_HIGHSHELF,
    DSP_LADDER,
    /* delay + utilities */
    DSP_DELAY,
    DSP_DELAYF,
    DSP_DELAYC,
    DSP_COMB,
    DSP_ALLPASS,
    DSP_SAH,
    DSP_LATCH,
    DSP_COUNTER,
    /* sample tables (host buffers) */
    DSP_PEEK,
    DSP_WAVE,
    DSP_PLAY,
    /* feedback */
    DSP_FBREAD,
    DSP_FBWRITE,
} dsp_node_type;

/* ---- host sample tables ---- */

/* Host access to sample tables (Max buffer~). Must outlive every graph
 * compiled with it. */
typedef struct {
    void* host;
    /* Message thread, at compile: a handle for name, or NULL on failure
     * (compile error). The table need not exist yet. */
    void* (*acquire)(void* host, const char* name);
    /* Message thread, from dsp_graph_free. */
    void  (*release)(void* host, void* handle);
    /* Audio thread, once per block per node: channel-interleaved samples, or
     * NULL when there is no table (node outputs 0; unlock is not called).
     * Writes frame count, channel count and the table's sample rate. */
    const float* (*lock)(void* handle, long* frames, long* channels, double* sr);
    void  (*unlock)(void* handle);
} dsp_table_host;

typedef struct {
    int voice;                     /* value of the `voice` token, 0-based */
    int voices;                    /* value of the `voices` token, >= 1 */
    const dsp_table_host* tables;  /* NULL: peek, wave and play are compile errors */
} dsp_compile_options;

/* ---- node struct ---- */

struct dsp_node;
typedef void (*dsp_pull_fn)(struct dsp_node* node, long n);

/* named runtime parameter: target is written by the message thread */
typedef struct {
    char            name[DSP_PARAM_NAME_LEN];
    _Atomic double  target;
    double          current;        /* smoothed value (audio thread only) */
    double          deflt;          /* default from the expression text */
    double          coeff;          /* one-pole smoothing coefficient */
    int             header;         /* declared by 'def param' (message thread only) */
    int             user_set;       /* set by dsp_graph_set_param (message thread only) */
} dsp_param;

typedef struct dsp_node {
    dsp_node_type   type;
    dsp_pull_fn     pull;
    double*         out;            /* pre-allocated output buffer */
    struct dsp_node* in[DSP_MAX_INPUTS];
    int             n_inputs;
    int             visited;        /* per-block re-pull guard */

    union {
        double      constant;       /* DSP_CONST; DSP_MS stores sr/1000 */
        int         inlet_idx;      /* DSP_INPUT */
        struct {
            double  phase;
            double  inv_sr;
        } osc;                      /* DSP_SINOSC, DSP_PHASOR, DSP_TRI, DSP_SAW, DSP_PULSE,
                                       DSP_SAWBL, DSP_PULSEBL */
        struct {
            double  phase;
            double  inv_sr;
            double  prev_trig;
        } sync;                     /* DSP_SYNCPHASOR */
        struct {
            double  phase;
            double  inv_sr;
            int     pending;        /* emit impulse on next sample */
        } impulse;                  /* DSP_IMPULSE */
        uint64_t    rng_state;      /* DSP_NOISE */
        struct {
            double  b[7];
            uint64_t rng;
        } pink;                     /* DSP_PINK (Kellet filter) */
        struct {
            double  y;
            uint64_t rng;
        } brown;                    /* DSP_BROWN */
        struct {
            dsp_param* p;
        } param;                    /* DSP_PARAM */
        struct {
            double  threshold;
            uint64_t rng;
            double  inv_sr;
        } dust;                     /* DSP_DUST */
        struct {
            double  env;
            double  prev_trig;
            double  inv_sr;
        } decay;                    /* DSP_DECAY */
        struct {
            double  phase;          /* 0..1 ramp progress */
            double  prev_trig;
            double  inv_sr;
            int     active;
        } line;                     /* DSP_LINE */
        struct {
            double  env;
            double  prev_trig;
            double  inv_sr;
            int     stage;          /* 0=idle, 1=attack, 2=release */
        } ar;                       /* DSP_AR */
        struct {
            double  env;
            double  rel_step;       /* per-sample release decrement */
            double  inv_sr;
            int     stage;          /* 0=idle 1=attack 2=decay 3=sustain 4=release */
            int     gate_on;
        } adsr;                     /* DSP_ADSR */
        struct {
            double  env;
            double  inv_sr;
            double  last_atk, last_rel;
            double  ca, cr;         /* cached attack/release coefficients */
        } follow;                   /* DSP_FOLLOW */
        struct {
            double  y1;
            double  inv_sr;
            double  last_p;         /* cached cutoff or time */
            double  coeff;
        } onepole;                  /* DSP_ONEPOLE, DSP_HP1, DSP_LAG */
        struct {
            double  y1;
            double  inv_sr;
        } slew;                     /* DSP_SLEW */
        struct {
            double  ic1eq;
            double  ic2eq;
            double  inv_sr;
            double  last_fc, last_q;
            double  k, a1, a2, a3;  /* cached coefficients */
        } svf;                      /* DSP_SVF{LP,HP,BP,NOTCH} */
        struct {
            double  w1, w2;
        } biquad;                   /* DSP_BIQUAD */
        struct {
            double  w1, w2;
            double  inv_sr;
            double  last_fc, last_q, last_gain;
            double  b0, b1, b2, a1, a2;  /* cached, normalized by a0 */
        } eq;                       /* DSP_PEQ, DSP_LOWSHELF, DSP_HIGHSHELF */
        struct {
            double  s[4];
            double  inv_sr;
            double  last_fc;
            double  g;
        } ladder;                   /* DSP_LADDER */
        struct {
            double* buf;
            long    buf_len;
            long    write_pos;
            double  lp;             /* DSP_COMB damping state */
        } delay;                    /* DSP_DELAY, DSP_DELAYF, DSP_DELAYC,
                                       DSP_COMB, DSP_ALLPASS */
        struct {
            double  held;
            double  prev_trig;
        } sah;                      /* DSP_SAH */
        struct {
            double  held;
        } latch;                    /* DSP_LATCH */
        struct {
            double  count;          /* -1 before the first trigger */
            double  prev_trig;
        } counter;                  /* DSP_COUNTER */
        struct {
            int     bus_idx;
        } fb;                       /* DSP_FBREAD, DSP_FBWRITE */
        struct {
            const dsp_table_host* host;
            void*   handle;         /* from host->acquire */
            double  pos;            /* DSP_PLAY: frame position, -1 before a trigger */
            double  prev_trig;      /* DSP_PLAY */
            double  inv_sr;         /* DSP_PLAY: 1 / graph sample rate */
        } table;                    /* DSP_PEEK, DSP_WAVE, DSP_PLAY */
    } state;
} dsp_node;

/* ---- graph struct ---- */

typedef struct {
    dsp_node    nodes[DSP_MAX_NODES];
    int         node_count;
    dsp_node*   root[DSP_MAX_OUTPUTS];  /* one root per output channel */
    int         num_roots;              /* how many outputs the expression produces */
    double*     buffer_pool;            /* single alloc for all buffers */
    long        vector_size;
    double      sample_rate;
    double*     fb_bufs[DSP_MAX_FB_BUSES];   /* feedback bus buffers */
    dsp_node*   fb_writers[DSP_MAX_FB_BUSES]; /* fbwrite nodes (pulled explicitly) */
    int         fb_writer_count;
    dsp_param   params[DSP_MAX_PARAMS];
    int         param_count;
    const dsp_table_host* tables;       /* releases table handles on free */
} dsp_graph;

/*
 * Hand-off of a live graph between the message thread and the audio thread.
 * The audio thread bumps epoch before and after each block (odd = in a block).
 * The message thread frees a replaced graph once the block in flight ends.
 */
typedef struct {
    _Atomic(dsp_graph*) live;
    atomic_uint         epoch;
} dsp_graph_slot;

/* ---- compile-time function table ---- */

typedef struct {
    char name[DSP_FUNC_NAME_LEN];
    char body[DSP_FUNC_BODY_LEN];
} dsp_function;

/* header param declared by 'def param <name> <default>' */
typedef struct {
    char   name[DSP_PARAM_NAME_LEN];
    double deflt;
} dsp_param_decl;

typedef struct {
    dsp_function   funcs[DSP_MAX_FUNCTIONS];
    int            count;
    dsp_param_decl params[DSP_MAX_PARAMS];
    int            param_count;
} dsp_func_table;

/* ---- API ---- */

/*
 * Compile a stack-based DSP expression into a node graph.
 * Returns NULL on failure (error written to err buffer).
 * Caller must free with dsp_graph_free().
 */
dsp_graph* dsp_compile(const char* expr, double sr, long vs,
                       const dsp_func_table* funcs,
                       char* err, int errlen);

/*
 * dsp_compile with options: the `voice` and `voices` tokens, and host tables
 * for peek, wave and play. opts NULL: voice 0, voices 1, no tables.
 * Noise seeds also depend on the voice, so voices decorrelate; voice 0
 * matches dsp_compile.
 */
dsp_graph* dsp_compile_ex(const char* expr, double sr, long vs,
                          const dsp_func_table* funcs,
                          const dsp_compile_options* opts,
                          char* err, int errlen);

/*
 * Process one block through the graph.
 * ins/outs are Max signal buffer arrays. n = sampleframes.
 */
void dsp_graph_process(dsp_graph* g,
                       double** ins, long numins,
                       double** outs, long numouts, long n);

/*
 * Free a compiled graph and all its buffers.
 */
void dsp_graph_free(dsp_graph* g);

/*
 * Set a named parameter. Safe to call from the message thread while the
 * graph is processing. Returns 1 if found, 0 otherwise.
 */
int dsp_graph_set_param(dsp_graph* g, const char* name, double value);

/*
 * Set one param back to its default, smoothed like a set, and clear its
 * runtime-set mark. Message thread. Returns 1 if found, 0 otherwise; on
 * success writes the default to *deflt when deflt is not NULL.
 */
int dsp_graph_reset_param(dsp_graph* g, const char* name, double* deflt);

/* dsp_graph_reset_param for every param. Returns the number of params. */
int dsp_graph_reset_params(dsp_graph* g);

/*
 * Copy parameter values from src into same-named params of dst whose
 * default is unchanged. Keeps runtime-set values across a recompile.
 * A header param (def param) also keeps a runtime-set value when its
 * default changed.
 */
void dsp_graph_inherit_params(dsp_graph* dst, const dsp_graph* src);

/* Graph slot: dsp_slot_process runs on the audio thread, the rest on the
 * message thread. dsp_slot_replace frees the previous graph. */
void       dsp_slot_init(dsp_graph_slot* s);
void       dsp_slot_replace(dsp_graph_slot* s, dsp_graph* g);
/* dsp_slot_replace in two steps, so a caller can lock only the exchange:
 * retire waits for a block that may hold old, then frees it. */
dsp_graph* dsp_slot_exchange(dsp_graph_slot* s, dsp_graph* g);
void       dsp_slot_retire(dsp_graph_slot* s, dsp_graph* old);
dsp_graph* dsp_slot_get(dsp_graph_slot* s);
int        dsp_slot_process(dsp_graph_slot* s,
                            double** ins, long numins,
                            double** outs, long numouts, long n);

/*
 * Compile-time function table management.
 * dsp_func_define with name "param" and body "<name> <number>" declares a
 * header param instead: every compiled graph has it, and def bodies see it.
 * Re-declaring replaces the default. undef and clear cover both kinds.
 */
void dsp_func_table_init(dsp_func_table* ft);
int  dsp_func_define(dsp_func_table* ft, const char* name, const char* body,
                     char* err, int errlen);
int  dsp_func_undef(dsp_func_table* ft, const char* name);
void dsp_func_clear(dsp_func_table* ft);

/*
 * Load definitions from a text buffer (file contents).
 * Each non-blank, non-comment line must be: def <name> <body...>
 * or: def param <name> <number>
 * Lines starting with '#' (after optional whitespace) are comments.
 * Returns number of defs loaded, or -1 on error (message in err).
 */
int  dsp_func_load_text(dsp_func_table* ft, const char* text,
                        char* err, int errlen);

/*
 * Header params ("def param <name> <default>", default printed with %.17g),
 * then functions ("def <name> <body>"), one per line. Feeding the text to
 * dsp_func_load_text rebuilds an equal table. Returns the length written, or
 * -1 if it does not fit in outlen (out then holds "").
 */
int  dsp_func_table_text(const dsp_func_table* ft, char* out, int outlen);

/*
 * v as the shortest text that reads back as v, always with a '.' or an
 * exponent so Joy reads a float ("220.0", "0.1", "1e+20"). Max's
 * atom_gettext keeps 6 digits. Returns snprintf's result.
 */
int  dsp_format_number(char* buf, size_t n, double v);

/*
 * Split an editor block (the `code` message). '#' comments run to the end
 * of any line. Lines starting with "def" are definitions, as in
 * dsp_func_load_text; the other non-blank lines join, space-separated, into
 * expr (empty when there are none). Definitions apply only when every line
 * succeeds. Returns the number of definitions, or -1 (message in err).
 */
int  dsp_code_split(dsp_func_table* ft, const char* text,
                    char* expr, int exprlen, char* err, int errlen);

/*
 * The i-th compiler builtin, i from 0; NULL past the end. Covers ops and
 * their aliases, stateful nodes, keywords, stack words, in1..in8 and the
 * feedback taps. *n_inputs (optional) is the stack input count, -1 when
 * the word has none fixed.
 */
const char* dsp_builtin_name(int i, int* n_inputs);

#endif /* DSP_GRAPH_H */
