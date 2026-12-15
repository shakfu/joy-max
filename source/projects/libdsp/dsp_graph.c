/*
 *  dsp_graph.c -- Tokenizer, compiler, and pull functions for DSP graphs
 *
 *  Compiles stack-based expressions into a pull-based DSP node graph.
 *  No Joy headers, no GC, no linked-list allocation in the hot path.
 */

#include "dsp_graph.h"

#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define TWO_PI (2.0 * M_PI)

/* Use Max allocator when available, else stdlib */
#ifdef SYSMEM_NEWPTR
#define DSP_ALLOC(sz)    sysmem_newptr((long)(sz))
#define DSP_FREE(p)      sysmem_freeptr(p)
#else
#define DSP_ALLOC(sz)    malloc(sz)
#define DSP_FREE(p)      free(p)
#endif

/* ---- tokenizer ---- */

typedef enum {
    TOK_NUMBER,
    TOK_SYMBOL,
    TOK_END,
} dsp_tok_type;

typedef struct {
    dsp_tok_type type;
    double       number;
    char         symbol[64];
} dsp_token;

typedef struct {
    const char* src;
    int         pos;
} dsp_tokenizer;

static void tok_init(dsp_tokenizer* t, const char* src)
{
    t->src = src;
    t->pos = 0;
}

static void tok_skip_ws(dsp_tokenizer* t)
{
    while (t->src[t->pos] && isspace((unsigned char)t->src[t->pos]))
        t->pos++;
}

static dsp_token tok_next(dsp_tokenizer* t)
{
    dsp_token tok;
    memset(&tok, 0, sizeof(tok));

    tok_skip_ws(t);
    if (!t->src[t->pos]) {
        tok.type = TOK_END;
        return tok;
    }

    const char* s = t->src + t->pos;

    /* negative literal: '-' followed by digit, at start or after whitespace */
    if (s[0] == '-' && s[1] && (isdigit((unsigned char)s[1]) || s[1] == '.')) {
        char* end;
        tok.number = strtod(s, &end);
        tok.type = TOK_NUMBER;
        t->pos += (int)(end - s);
        return tok;
    }

    /* number */
    if (isdigit((unsigned char)s[0]) || (s[0] == '.' && isdigit((unsigned char)s[1]))) {
        char* end;
        tok.number = strtod(s, &end);
        tok.type = TOK_NUMBER;
        t->pos += (int)(end - s);
        return tok;
    }

    /* symbol: alphanumeric or single-char operator */
    if (isalpha((unsigned char)s[0]) || s[0] == '_') {
        int i = 0;
        while (s[i] && (isalnum((unsigned char)s[i]) || s[i] == '_') && i < 63) {
            tok.symbol[i] = s[i];
            i++;
        }
        tok.symbol[i] = '\0';
        tok.type = TOK_SYMBOL;
        t->pos += i;
        return tok;
    }

    /* single-char operators: + - * / */
    tok.symbol[0] = s[0];
    tok.symbol[1] = '\0';
    tok.type = TOK_SYMBOL;
    t->pos += 1;
    return tok;
}

/* ---- pull functions ---- */

static inline void dsp_pull(dsp_node* node, long n)
{
    if (node->visited) return;
    node->visited = 1;
    node->pull(node, n);
}

static void pull_const(dsp_node* node, long n)
{
    double v = node->state.constant;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = v;
}

static void pull_input(dsp_node* node, long n)
{
    /* out pointer is set to Max inlet buffer each block -- nothing to do */
    (void)node;
    (void)n;
}

/* --- binary math --- */

static void pull_add(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = a[i] + b[i];
}

static void pull_sub(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = a[i] - b[i];
}

static void pull_mul(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = a[i] * b[i];
}

static void pull_div(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (b[i] != 0.0) ? a[i] / b[i] : 0.0;
}

static void pull_pow(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = pow(a[i], b[i]);
}

static void pull_min(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] < b[i]) ? a[i] : b[i];
}

static void pull_max(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] > b[i]) ? a[i] : b[i];
}

static void pull_mod(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (b[i] != 0.0) ? fmod(a[i], b[i]) : 0.0;
}

/* --- comparison --- */

#define DEF_CMP_PULL(name, op) \
static void pull_##name(dsp_node* node, long n) \
{ \
    dsp_pull(node->in[0], n); \
    dsp_pull(node->in[1], n); \
    double* a = node->in[0]->out; \
    double* b = node->in[1]->out; \
    double* out = node->out; \
    for (long i = 0; i < n; i++) \
        out[i] = (a[i] op b[i]) ? 1.0 : 0.0; \
}

DEF_CMP_PULL(gt,  >)
DEF_CMP_PULL(lt,  <)
DEF_CMP_PULL(gte, >=)
DEF_CMP_PULL(lte, <=)
DEF_CMP_PULL(eq,  ==)
DEF_CMP_PULL(neq, !=)

#undef DEF_CMP_PULL

/* --- ternary math --- */

static void pull_clip(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* val = node->in[0]->out;
    double* lo  = node->in[1]->out;
    double* hi  = node->in[2]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++) {
        double v = val[i];
        if (v < lo[i]) v = lo[i];
        if (v > hi[i]) v = hi[i];
        out[i] = v;
    }
}

static void pull_mix(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* t = node->in[2]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = a[i] + (b[i] - a[i]) * t[i];
}

/* --- unary math --- */

static void pull_neg(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = -a[i];
}

static void pull_abs(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = fabs(a[i]);
}

static void pull_sin(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = sin(a[i]);
}

static void pull_cos(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = cos(a[i]);
}

static void pull_tanh_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = tanh(a[i]);
}

static void pull_exp(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = exp(a[i]);
}

static void pull_log_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] > 0.0) ? log(a[i]) : 0.0;
}

static void pull_sqrt_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] >= 0.0) ? sqrt(a[i]) : 0.0;
}

static void pull_wrap(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = a[i] - floor(a[i]);
}

static void pull_fold(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++) {
        /* triangle-fold into [0,1): phase in [0,2) then fold back */
        double v = a[i] - floor(a[i]);  /* wrap to [0,1) */
        v *= 2.0;                        /* scale to [0,2) */
        if (v > 1.0) v = 2.0 - v;       /* fold back */
        out[i] = v;
    }
}

static void pull_floor(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = floor(a[i]);
}

static void pull_ceil(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = ceil(a[i]);
}

static void pull_round(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = round(a[i]);
}

static void pull_sign(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] > 0.0) ? 1.0 : (a[i] < 0.0) ? -1.0 : 0.0;
}

static void pull_db2a(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = pow(10.0, a[i] / 20.0);
}

static void pull_a2db(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++) {
        double v = fabs(a[i]);
        out[i] = (v > 0.0) ? 20.0 * log10(v) : -120.0;
    }
}

static void pull_mtof(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = 440.0 * pow(2.0, (a[i] - 69.0) / 12.0);
}

static void pull_ftom(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = (a[i] > 0.0) ? 69.0 + 12.0 * log2(a[i] / 440.0) : 0.0;
}

/* --- stateful generators --- */

static void pull_sinosc(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        out[i] = sin(TWO_PI * phase);
        phase += freq[i] * inv_sr;
        /* keep phase in [0,1) to avoid float precision loss */
        phase -= (double)(long)phase;
        if (phase < 0.0) phase += 1.0;
    }
    node->state.osc.phase = phase;
}

static void pull_phasor(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        out[i] = phase;
        phase += freq[i] * inv_sr;
        phase -= (double)(long)phase;
        if (phase < 0.0) phase += 1.0;
    }
    node->state.osc.phase = phase;
}

/* xorshift64 RNG */
static inline uint64_t xorshift64(uint64_t* s)
{
    uint64_t x = *s;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *s = x;
    return x;
}

static void pull_noise(dsp_node* node, long n)
{
    double* out = node->out;
    uint64_t rng = node->state.rng_state;
    for (long i = 0; i < n; i++) {
        uint64_t r = xorshift64(&rng);
        /* map to [-1, 1] */
        out[i] = (double)(int64_t)r / (double)INT64_MAX;
    }
    node->state.rng_state = rng;
}

static inline double rng_bipolar(uint64_t* rng)
{
    return (double)(int64_t)xorshift64(rng) / (double)INT64_MAX;
}

/* pink noise -- Paul Kellet's refined filter on white noise (-3 dB/octave) */
static void pull_pink(dsp_node* node, long n)
{
    double* out = node->out;
    double* b = node->state.pink.b;
    uint64_t rng = node->state.pink.rng;
    double b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3], b4 = b[4], b5 = b[5], b6 = b[6];

    for (long i = 0; i < n; i++) {
        double white = rng_bipolar(&rng);
        b0 = 0.99886 * b0 + white * 0.0555179;
        b1 = 0.99332 * b1 + white * 0.0750759;
        b2 = 0.96900 * b2 + white * 0.1538520;
        b3 = 0.86650 * b3 + white * 0.3104856;
        b4 = 0.55000 * b4 + white * 0.5329522;
        b5 = -0.7616 * b5 - white * 0.0168980;
        out[i] = (b0 + b1 + b2 + b3 + b4 + b5 + b6 + white * 0.5362) * 0.11;
        b6 = white * 0.115926;
    }

    b[0] = b0; b[1] = b1; b[2] = b2; b[3] = b3; b[4] = b4; b[5] = b5; b[6] = b6;
    node->state.pink.rng = rng;
}

/* brown noise -- leaky integrated white noise (-6 dB/octave) */
static void pull_brown(dsp_node* node, long n)
{
    double* out = node->out;
    double y = node->state.brown.y;
    uint64_t rng = node->state.brown.rng;
    for (long i = 0; i < n; i++) {
        y = (y + 0.02 * rng_bipolar(&rng)) / 1.02;
        out[i] = y * 3.5;
    }
    node->state.brown.y = y;
    node->state.brown.rng = rng;
}

/* dust -- random impulses at a given density (Hz) */
static void pull_dust(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* density = node->in[0]->out;
    double* out = node->out;
    uint64_t rng = node->state.dust.rng;
    double inv_sr = node->state.dust.inv_sr;

    for (long i = 0; i < n; i++) {
        uint64_t r = xorshift64(&rng);
        double rand_val = (double)(r >> 11) / (double)(UINT64_MAX >> 11); /* [0,1) */
        double thresh = density[i] * inv_sr;
        out[i] = (rand_val < thresh) ? 1.0 : 0.0;
    }
    node->state.dust.rng = rng;
}

static void pull_tri(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        /* triangle: 4*|phase - 0.5| - 1, where phase in [0,1) */
        out[i] = 4.0 * fabs(phase - 0.5) - 1.0;
        phase += freq[i] * inv_sr;
        phase -= (double)(long)phase;
        if (phase < 0.0) phase += 1.0;
    }
    node->state.osc.phase = phase;
}

static void pull_saw(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        out[i] = 2.0 * phase - 1.0;
        phase += freq[i] * inv_sr;
        phase -= (double)(long)phase;
        if (phase < 0.0) phase += 1.0;
    }
    node->state.osc.phase = phase;
}

static void pull_pulse(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* freq = node->in[0]->out;
    double* duty = node->in[1]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        out[i] = (phase < duty[i]) ? 1.0 : -1.0;
        phase += freq[i] * inv_sr;
        phase -= (double)(long)phase;
        if (phase < 0.0) phase += 1.0;
    }
    node->state.osc.phase = phase;
}

/* --- envelope --- */

/* decay -- triggered exponential decay. Inputs: trig, time_s */
static void pull_decay(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* trig = node->in[0]->out;
    double* time_s = node->in[1]->out;
    double* out = node->out;
    double env = node->state.decay.env;
    double prev = node->state.decay.prev_trig;
    double inv_sr = node->state.decay.inv_sr;

    for (long i = 0; i < n; i++) {
        /* rising edge trigger */
        if (trig[i] > 0.0 && prev <= 0.0)
            env = 1.0;
        prev = trig[i];

        out[i] = env;

        /* exponential decay */
        double t = time_s[i];
        if (t > 0.0001) {
            double coeff = exp(-inv_sr / t);
            env *= coeff;
        } else {
            env = 0.0;
        }
    }
    node->state.decay.env = env;
    node->state.decay.prev_trig = prev;
}

/* line -- triggered linear ramp 0->1. Inputs: trig, time_s */
static void pull_line(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* trig   = node->in[0]->out;
    double* time_s = node->in[1]->out;
    double* out    = node->out;
    double phase   = node->state.line.phase;
    double prev    = node->state.line.prev_trig;
    double inv_sr  = node->state.line.inv_sr;
    int    active  = node->state.line.active;

    for (long i = 0; i < n; i++) {
        if (trig[i] > 0.0 && prev <= 0.0) {
            phase = 0.0;
            active = 1;
        }
        prev = trig[i];

        out[i] = phase;

        if (active) {
            double t = time_s[i];
            if (t > 0.0001) {
                phase += inv_sr / t;
                if (phase >= 1.0) {
                    phase = 1.0;
                    active = 0;
                }
            } else {
                phase = 1.0;
                active = 0;
            }
        }
    }
    node->state.line.phase = phase;
    node->state.line.prev_trig = prev;
    node->state.line.active = active;
}

/* ar -- triggered attack/release envelope. Inputs: trig, attack_s, release_s */
static void pull_ar(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* trig   = node->in[0]->out;
    double* atk_s  = node->in[1]->out;
    double* rel_s  = node->in[2]->out;
    double* out    = node->out;
    double env     = node->state.ar.env;
    double prev    = node->state.ar.prev_trig;
    double inv_sr  = node->state.ar.inv_sr;
    int    stage   = node->state.ar.stage;

    for (long i = 0; i < n; i++) {
        if (trig[i] > 0.0 && prev <= 0.0) {
            stage = 1; /* attack */
        }
        prev = trig[i];

        out[i] = env;

        if (stage == 1) {
            double a = atk_s[i];
            if (a > 0.0001) {
                env += inv_sr / a;
                if (env >= 1.0) {
                    env = 1.0;
                    stage = 2; /* release */
                }
            } else {
                env = 1.0;
                stage = 2;
            }
        } else if (stage == 2) {
            double r = rel_s[i];
            if (r > 0.0001) {
                env -= inv_sr / r;
                if (env <= 0.0) {
                    env = 0.0;
                    stage = 0; /* idle */
                }
            } else {
                env = 0.0;
                stage = 0;
            }
        }
    }
    node->state.ar.env = env;
    node->state.ar.prev_trig = prev;
    node->state.ar.stage = stage;
}

/* --- filters --- */

/* cached coefficients: recompute only when the control input changes */
static inline double onepole_coeff(dsp_node* node, double fc)
{
    if (fc != node->state.onepole.last_p) {
        node->state.onepole.last_p = fc;
        node->state.onepole.coeff = 1.0 - exp(-TWO_PI * fc * node->state.onepole.inv_sr);
    }
    return node->state.onepole.coeff;
}

static inline double lag_coeff(dsp_node* node, double t)
{
    if (t != node->state.onepole.last_p) {
        node->state.onepole.last_p = t;
        node->state.onepole.coeff = (t > 0.0001)
            ? 1.0 - exp(-node->state.onepole.inv_sr / t) : 1.0;
    }
    return node->state.onepole.coeff;
}

static void pull_onepole(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig = node->in[0]->out;
    double* fc  = node->in[1]->out;
    double* out = node->out;
    double y1 = node->state.onepole.y1;

    for (long i = 0; i < n; i++) {
        y1 += onepole_coeff(node, fc[i]) * (sig[i] - y1);
        out[i] = y1;
    }
    node->state.onepole.y1 = y1;
}

static void pull_hp1(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig = node->in[0]->out;
    double* fc  = node->in[1]->out;
    double* out = node->out;
    double y1 = node->state.onepole.y1;

    for (long i = 0; i < n; i++) {
        y1 += onepole_coeff(node, fc[i]) * (sig[i] - y1);
        out[i] = sig[i] - y1;
    }
    node->state.onepole.y1 = y1;
}

/* lag -- exponential smoothing parameterized by time constant (seconds) */
static void pull_lag(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig = node->in[0]->out;
    double* time_s = node->in[1]->out;
    double* out = node->out;
    double y1 = node->state.onepole.y1;

    for (long i = 0; i < n; i++) {
        y1 += lag_coeff(node, time_s[i]) * (sig[i] - y1);
        out[i] = y1;
    }
    node->state.onepole.y1 = y1;
}

/* slew -- rate limiter with separate rise/fall times */
static void pull_slew(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* sig = node->in[0]->out;
    double* rise_s = node->in[1]->out;
    double* fall_s = node->in[2]->out;
    double* out = node->out;
    double y1 = node->state.slew.y1;
    double inv_sr = node->state.slew.inv_sr;

    for (long i = 0; i < n; i++) {
        double target = sig[i];
        double delta = target - y1;
        if (delta > 0.0) {
            double rise = rise_s[i];
            if (rise > 0.0001) {
                double max_rise = inv_sr / rise;
                if (delta > max_rise) delta = max_rise;
            }
        } else if (delta < 0.0) {
            double fall = fall_s[i];
            if (fall > 0.0001) {
                double max_fall = -inv_sr / fall;
                if (delta < max_fall) delta = max_fall;
            }
        }
        y1 += delta;
        out[i] = y1;
    }
    node->state.slew.y1 = y1;
}

/* SVF (Zavalishin/Simper topology) -- shared tick, different output taps */
static inline void svf_tick(dsp_node* node, double input, double cutoff_hz, double q,
                            double* lp, double* bp, double* hp)
{
    if (cutoff_hz != node->state.svf.last_fc || q != node->state.svf.last_q) {
        node->state.svf.last_fc = cutoff_hz;
        node->state.svf.last_q = q;
        double g = tan(M_PI * cutoff_hz * node->state.svf.inv_sr);
        double k = 1.0 / (q < 0.01 ? 0.01 : q);   /* q <= 0 would make k inf/negative */
        double a1 = 1.0 / (1.0 + g * (g + k));
        node->state.svf.k = k;
        node->state.svf.a1 = a1;
        node->state.svf.a2 = g * a1;
        node->state.svf.a3 = g * g * a1;
    }
    double k  = node->state.svf.k;
    double a1 = node->state.svf.a1;
    double a2 = node->state.svf.a2;
    double a3 = node->state.svf.a3;
    double ic1eq = node->state.svf.ic1eq;
    double ic2eq = node->state.svf.ic2eq;

    double v3 = input - ic2eq;
    double v1 = a1 * ic1eq + a2 * v3;
    double v2 = ic2eq + a2 * ic1eq + a3 * v3;

    node->state.svf.ic1eq = 2.0 * v1 - ic1eq;
    node->state.svf.ic2eq = 2.0 * v2 - ic2eq;

    *lp = v2;
    *bp = v1;
    *hp = input - k * v1 - v2;
}

#define DEF_SVF_PULL(name, tap) \
static void pull_##name(dsp_node* node, long n) \
{ \
    dsp_pull(node->in[0], n); \
    dsp_pull(node->in[1], n); \
    dsp_pull(node->in[2], n); \
    double* sig = node->in[0]->out; \
    double* fc  = node->in[1]->out; \
    double* qp  = node->in[2]->out; \
    double* out = node->out; \
    for (long i = 0; i < n; i++) { \
        double lp, bp, hp; \
        svf_tick(node, sig[i], fc[i], qp[i], &lp, &bp, &hp); \
        out[i] = (tap); \
    } \
}

DEF_SVF_PULL(svflp,    lp)
DEF_SVF_PULL(svfhp,    hp)
DEF_SVF_PULL(svfbp,    bp)
DEF_SVF_PULL(svfnotch, lp + hp)

#undef DEF_SVF_PULL

/* biquad -- direct form II transposed */
static void pull_biquad(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    dsp_pull(node->in[3], n);
    dsp_pull(node->in[4], n);
    dsp_pull(node->in[5], n);
    double* sig   = node->in[0]->out;
    double* cb0   = node->in[1]->out;
    double* cb1   = node->in[2]->out;
    double* cb2   = node->in[3]->out;
    double* ca1   = node->in[4]->out;
    double* ca2   = node->in[5]->out;
    double* out   = node->out;
    double w1 = node->state.biquad.w1;
    double w2 = node->state.biquad.w2;

    for (long i = 0; i < n; i++) {
        double x = sig[i];
        double y = cb0[i] * x + w1;
        w1 = cb1[i] * x - ca1[i] * y + w2;
        w2 = cb2[i] * x - ca2[i] * y;
        out[i] = y;
    }
    node->state.biquad.w1 = w1;
    node->state.biquad.w2 = w2;
}

/* --- delay --- */

static void pull_delay(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig  = node->in[0]->out;
    double* time = node->in[1]->out;
    double* out  = node->out;
    double* buf  = node->state.delay.buf;
    long buf_len = node->state.delay.buf_len;
    long wp      = node->state.delay.write_pos;

    for (long i = 0; i < n; i++) {
        buf[wp] = sig[i];
        long delay_samps = (long)time[i];
        if (delay_samps < 0) delay_samps = 0;
        if (delay_samps >= buf_len) delay_samps = buf_len - 1;
        long rp = wp - delay_samps;
        if (rp < 0) rp += buf_len;
        out[i] = buf[rp];
        wp++;
        if (wp >= buf_len) wp = 0;
    }
    node->state.delay.write_pos = wp;
}

static void pull_delayf(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig  = node->in[0]->out;
    double* time = node->in[1]->out;
    double* out  = node->out;
    double* buf  = node->state.delay.buf;
    long buf_len = node->state.delay.buf_len;
    long wp      = node->state.delay.write_pos;

    for (long i = 0; i < n; i++) {
        buf[wp] = sig[i];
        double d = time[i];
        if (d < 0.0) d = 0.0;
        if (d >= (double)(buf_len - 1)) d = (double)(buf_len - 2);
        long d_int = (long)d;
        double frac = d - (double)d_int;
        long rp0 = wp - d_int;
        if (rp0 < 0) rp0 += buf_len;
        long rp1 = rp0 - 1;
        if (rp1 < 0) rp1 += buf_len;
        out[i] = buf[rp0] + frac * (buf[rp1] - buf[rp0]);
        wp++;
        if (wp >= buf_len) wp = 0;
    }
    node->state.delay.write_pos = wp;
}

static void pull_delayc(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig  = node->in[0]->out;
    double* time = node->in[1]->out;
    double* out  = node->out;
    double* buf  = node->state.delay.buf;
    long buf_len = node->state.delay.buf_len;
    long wp      = node->state.delay.write_pos;

    for (long i = 0; i < n; i++) {
        buf[wp] = sig[i];
        double d = time[i];
        if (d < 0.0) d = 0.0;
        if (d >= (double)(buf_len - 2)) d = (double)(buf_len - 3);
        long d_int = (long)d;
        double frac = d - (double)d_int;

        long rp0 = wp - d_int;
        if (rp0 < 0) rp0 += buf_len;
        long rpm1 = rp0 + 1;
        if (rpm1 >= buf_len) rpm1 -= buf_len;
        long rp1 = rp0 - 1;
        if (rp1 < 0) rp1 += buf_len;
        long rp2 = rp0 - 2;
        if (rp2 < 0) rp2 += buf_len;

        double ym1 = buf[rpm1];
        double y0  = buf[rp0];
        double y1  = buf[rp1];
        double y2  = buf[rp2];

        /* cubic Hermite interpolation */
        double c0 = y0;
        double c1 = 0.5 * (y1 - ym1);
        double c2 = ym1 - 2.5 * y0 + 2.0 * y1 - 0.5 * y2;
        double c3 = 0.5 * (y2 - ym1) + 1.5 * (y0 - y1);
        out[i] = ((c3 * frac + c2) * frac + c1) * frac + c0;

        wp++;
        if (wp >= buf_len) wp = 0;
    }
    node->state.delay.write_pos = wp;
}

/* --- utilities --- */

static void pull_sah(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* sig  = node->in[0]->out;
    double* trig = node->in[1]->out;
    double* out  = node->out;
    double held  = node->state.sah.held;
    double prev  = node->state.sah.prev_trig;

    for (long i = 0; i < n; i++) {
        /* rising edge: previous <= 0, current > 0 */
        if (trig[i] > 0.0 && prev <= 0.0)
            held = sig[i];
        prev = trig[i];
        out[i] = held;
    }
    node->state.sah.held = held;
    node->state.sah.prev_trig = prev;
}

static void pull_latch(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* sig = node->in[0]->out;
    double* out = node->out;
    double held = node->state.latch.held;

    for (long i = 0; i < n; i++) {
        if (sig[i] != 0.0)
            held = sig[i];
        out[i] = held;
    }
    node->state.latch.held = held;
}

/* --- feedback --- */

static void pull_fbread(dsp_node* node, long n)
{
    /* output was pre-filled from the feedback bus at the start of process */
    (void)node;
    (void)n;
}

static void pull_fbwrite(dsp_node* node, long n)
{
    /* fbwrite is a sink: pulls its input, writes to fb bus buffer, no output */
    dsp_pull(node->in[0], n);
    /* actual write to fb bus happens in dsp_graph_process after pulling */
    /* we store input in our output buffer as a staging area */
    double* sig = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = sig[i];
}

/* --- extra unary/binary math --- */

static void pull_tan_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = tan(a[i]);
}

static void pull_atan_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = atan(a[i]);
}

static void pull_atan2_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* y = node->in[0]->out;
    double* x = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = atan2(y[i], x[i]);
}

static void pull_hypot_fn(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* a = node->in[0]->out;
    double* b = node->in[1]->out;
    double* out = node->out;
    for (long i = 0; i < n; i++)
        out[i] = hypot(a[i], b[i]);
}

/* ms -> samples; factor (sr/1000) stored in state.constant */
static void pull_ms(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* a = node->in[0]->out;
    double* out = node->out;
    double k = node->state.constant;
    for (long i = 0; i < n; i++)
        out[i] = a[i] * k;
}

/* --- named runtime parameter (smoothed) --- */

static void pull_param(dsp_node* node, long n)
{
    dsp_param* p = node->state.param.p;
    double target = atomic_load_explicit(&p->target, memory_order_relaxed);
    double cur = p->current;
    double* out = node->out;

    if (cur == target) {
        for (long i = 0; i < n; i++)
            out[i] = cur;
        return;
    }
    double coeff = p->coeff;
    double eps = 1e-9 * (1.0 + fabs(target));
    for (long i = 0; i < n; i++) {
        cur += coeff * (target - cur);
        if (fabs(target - cur) <= eps)
            cur = target;
        out[i] = cur;
    }
    p->current = cur;
}

/* --- band-limited oscillators (PolyBLEP) --- */

/* PolyBLEP residual for a unit step at t=0, phase t in [0,1), increment dt */
static inline double polyblep(double t, double dt)
{
    if (dt <= 0.0) return 0.0;
    if (t < dt) {
        t /= dt;
        return t + t - t * t - 1.0;
    }
    if (t > 1.0 - dt) {
        t = (t - 1.0) / dt;
        return t * t + t + t + 1.0;
    }
    return 0.0;
}

static inline double wrap01(double x)
{
    return x - floor(x);
}

static inline double osc_advance(double phase, double inc)
{
    phase += inc;
    phase -= (double)(long)phase;
    if (phase < 0.0) phase += 1.0;
    return phase;
}

static void pull_sawbl(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        double inc = freq[i] * inv_sr;
        double dt = fabs(inc);
        double v = 2.0 * phase - 1.0;
        /* the falling edge sits at phase 0; mirror the phase for negative freq */
        if (inc >= 0.0)
            v -= polyblep(phase, dt);
        else
            v += polyblep(1.0 - phase, dt);
        out[i] = v;
        phase = osc_advance(phase, inc);
    }
    node->state.osc.phase = phase;
}

static void pull_pulsebl(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* freq = node->in[0]->out;
    double* duty = node->in[1]->out;
    double* out = node->out;
    double phase = node->state.osc.phase;
    double inv_sr = node->state.osc.inv_sr;

    for (long i = 0; i < n; i++) {
        double inc = freq[i] * inv_sr;
        double dt = fabs(inc);
        double w = duty[i];
        if (w < 0.0) w = 0.0;
        if (w > 1.0) w = 1.0;
        double v = (phase < w) ? 1.0 : -1.0;
        if (inc >= 0.0) {
            /* rising edge at 0, falling edge at w */
            v += polyblep(phase, dt);
            v -= polyblep(wrap01(phase - w), dt);
        } else {
            /* mirrored: falling edge at 0, rising edge at 1-w */
            double m = 1.0 - phase;
            v -= polyblep(wrap01(m), dt);
            v += polyblep(wrap01(m - (1.0 - w)), dt);
        }
        out[i] = v;
        phase = osc_advance(phase, inc);
    }
    node->state.osc.phase = phase;
}

/* syncphasor -- phasor with hard reset on rising edge. Inputs: freq, trig */
static void pull_syncphasor(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* freq = node->in[0]->out;
    double* trig = node->in[1]->out;
    double* out = node->out;
    double phase = node->state.sync.phase;
    double prev = node->state.sync.prev_trig;
    double inv_sr = node->state.sync.inv_sr;

    for (long i = 0; i < n; i++) {
        if (trig[i] > 0.0 && prev <= 0.0)
            phase = 0.0;
        prev = trig[i];
        out[i] = phase;
        phase = osc_advance(phase, freq[i] * inv_sr);
    }
    node->state.sync.phase = phase;
    node->state.sync.prev_trig = prev;
}

/* impulse -- 1.0 on the first sample of each period, else 0. Input: freq */
static void pull_impulse(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    double* freq = node->in[0]->out;
    double* out = node->out;
    double phase = node->state.impulse.phase;
    double inv_sr = node->state.impulse.inv_sr;
    int pending = node->state.impulse.pending;

    for (long i = 0; i < n; i++) {
        out[i] = pending ? 1.0 : 0.0;
        pending = 0;
        phase += freq[i] * inv_sr;
        if (phase >= 1.0 || phase < 0.0) {
            phase = wrap01(phase);
            pending = 1;
        }
    }
    node->state.impulse.phase = phase;
    node->state.impulse.pending = pending;
}

/* --- envelopes --- */

/* adsr -- gated envelope. Inputs: gate, attack_s, decay_s, sustain, release_s.
 * Segment times are the time to complete that segment. */
static void pull_adsr(dsp_node* node, long n)
{
    for (int k = 0; k < 5; k++)
        dsp_pull(node->in[k], n);
    double* gate  = node->in[0]->out;
    double* atk_s = node->in[1]->out;
    double* dec_s = node->in[2]->out;
    double* sus   = node->in[3]->out;
    double* rel_s = node->in[4]->out;
    double* out   = node->out;
    double env      = node->state.adsr.env;
    double rel_step = node->state.adsr.rel_step;
    double inv_sr   = node->state.adsr.inv_sr;
    int stage       = node->state.adsr.stage;
    int gate_on     = node->state.adsr.gate_on;

    for (long i = 0; i < n; i++) {
        int on = gate[i] > 0.0;
        if (on && !gate_on) {
            stage = 1;                      /* attack from current level */
        } else if (!on && gate_on && stage != 0) {
            double r = rel_s[i];
            if (r > 0.0001) {
                stage = 4;
                rel_step = env * inv_sr / r;
            } else {
                env = 0.0;
                stage = 0;
            }
        }
        gate_on = on;

        out[i] = env;

        double s = sus[i];
        if (s < 0.0) s = 0.0;
        if (s > 1.0) s = 1.0;

        switch (stage) {
        case 1: {
            double a = atk_s[i];
            env = (a > 0.0001) ? env + inv_sr / a : 1.0;
            if (env >= 1.0) { env = 1.0; stage = 2; }
            break;
        }
        case 2: {
            double d = dec_s[i];
            env = (d > 0.0001) ? env - (1.0 - s) * inv_sr / d : s;
            if (env <= s) { env = s; stage = 3; }
            break;
        }
        case 3:
            env = s;
            break;
        case 4:
            env -= rel_step;
            if (env <= 0.0) { env = 0.0; stage = 0; }
            break;
        default:
            break;
        }
    }
    node->state.adsr.env = env;
    node->state.adsr.rel_step = rel_step;
    node->state.adsr.stage = stage;
    node->state.adsr.gate_on = gate_on;
}

/* follow -- peak envelope follower. Inputs: signal, attack_s, release_s */
static void pull_follow(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* sig = node->in[0]->out;
    double* atk = node->in[1]->out;
    double* rel = node->in[2]->out;
    double* out = node->out;
    double env = node->state.follow.env;
    double inv_sr = node->state.follow.inv_sr;

    for (long i = 0; i < n; i++) {
        if (atk[i] != node->state.follow.last_atk) {
            node->state.follow.last_atk = atk[i];
            node->state.follow.ca = (atk[i] > 0.0001) ? exp(-inv_sr / atk[i]) : 0.0;
        }
        if (rel[i] != node->state.follow.last_rel) {
            node->state.follow.last_rel = rel[i];
            node->state.follow.cr = (rel[i] > 0.0001) ? exp(-inv_sr / rel[i]) : 0.0;
        }
        double x = fabs(sig[i]);
        double c = (x > env) ? node->state.follow.ca : node->state.follow.cr;
        env = x + c * (env - x);
        out[i] = env;
    }
    node->state.follow.env = env;
}

/* --- RBJ cookbook EQ: peaking, low shelf, high shelf --- */

static void eq_update(dsp_node* node, double fc, double q, double gain_db)
{
    if (fc == node->state.eq.last_fc && q == node->state.eq.last_q &&
        gain_db == node->state.eq.last_gain)
        return;
    node->state.eq.last_fc = fc;
    node->state.eq.last_q = q;
    node->state.eq.last_gain = gain_db;

    double sr = 1.0 / node->state.eq.inv_sr;
    if (fc < 1.0) fc = 1.0;
    if (fc > 0.49 * sr) fc = 0.49 * sr;
    if (q < 0.01) q = 0.01;

    double A = pow(10.0, gain_db / 40.0);
    double w0 = TWO_PI * fc / sr;
    double cw = cos(w0);
    double alpha = sin(w0) / (2.0 * q);
    double b0, b1, b2, a0, a1, a2;

    if (node->type == DSP_PEQ) {
        b0 = 1.0 + alpha * A;
        b1 = -2.0 * cw;
        b2 = 1.0 - alpha * A;
        a0 = 1.0 + alpha / A;
        a1 = -2.0 * cw;
        a2 = 1.0 - alpha / A;
    } else {
        double sa = 2.0 * sqrt(A) * alpha;
        if (node->type == DSP_LOWSHELF) {
            b0 = A * ((A + 1.0) - (A - 1.0) * cw + sa);
            b1 = 2.0 * A * ((A - 1.0) - (A + 1.0) * cw);
            b2 = A * ((A + 1.0) - (A - 1.0) * cw - sa);
            a0 = (A + 1.0) + (A - 1.0) * cw + sa;
            a1 = -2.0 * ((A - 1.0) + (A + 1.0) * cw);
            a2 = (A + 1.0) + (A - 1.0) * cw - sa;
        } else {
            b0 = A * ((A + 1.0) + (A - 1.0) * cw + sa);
            b1 = -2.0 * A * ((A - 1.0) + (A + 1.0) * cw);
            b2 = A * ((A + 1.0) + (A - 1.0) * cw - sa);
            a0 = (A + 1.0) - (A - 1.0) * cw + sa;
            a1 = 2.0 * ((A - 1.0) - (A + 1.0) * cw);
            a2 = (A + 1.0) - (A - 1.0) * cw - sa;
        }
    }
    node->state.eq.b0 = b0 / a0;
    node->state.eq.b1 = b1 / a0;
    node->state.eq.b2 = b2 / a0;
    node->state.eq.a1 = a1 / a0;
    node->state.eq.a2 = a2 / a0;
}

/* Inputs: signal, freq, Q, gain_db */
static void pull_rbj(dsp_node* node, long n)
{
    for (int k = 0; k < 4; k++)
        dsp_pull(node->in[k], n);
    double* sig  = node->in[0]->out;
    double* fc   = node->in[1]->out;
    double* qp   = node->in[2]->out;
    double* gain = node->in[3]->out;
    double* out  = node->out;
    double w1 = node->state.eq.w1;
    double w2 = node->state.eq.w2;

    for (long i = 0; i < n; i++) {
        eq_update(node, fc[i], qp[i], gain[i]);
        double x = sig[i];
        double y = node->state.eq.b0 * x + w1;
        w1 = node->state.eq.b1 * x - node->state.eq.a1 * y + w2;
        w2 = node->state.eq.b2 * x - node->state.eq.a2 * y;
        out[i] = y;
    }
    node->state.eq.w1 = w1;
    node->state.eq.w2 = w2;
}

/* ladder -- 4-pole lowpass with tanh-saturated resonance feedback.
 * Inputs: signal, freq, res (0..1; near 1 self-oscillates) */
static void pull_ladder(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* sig = node->in[0]->out;
    double* fc  = node->in[1]->out;
    double* res = node->in[2]->out;
    double* out = node->out;
    double* st  = node->state.ladder.s;
    double s0 = st[0], s1 = st[1], s2 = st[2], s3 = st[3];
    double inv_sr = node->state.ladder.inv_sr;

    for (long i = 0; i < n; i++) {
        if (fc[i] != node->state.ladder.last_fc) {
            double f = fc[i];
            if (f < 0.0) f = 0.0;
            if (f > 0.45 / inv_sr) f = 0.45 / inv_sr;
            node->state.ladder.last_fc = fc[i];
            node->state.ladder.g = 1.0 - exp(-TWO_PI * f * inv_sr);
        }
        double g = node->state.ladder.g;
        double r = res[i];
        if (r < 0.0) r = 0.0;
        double x = tanh(sig[i] - 4.0 * r * s3);
        s0 += g * (x  - s0);
        s1 += g * (s0 - s1);
        s2 += g * (s1 - s2);
        s3 += g * (s2 - s3);
        out[i] = s3;
    }
    st[0] = s0; st[1] = s1; st[2] = s2; st[3] = s3;
}

/* --- feedback delays --- */

/* read buf at d samples behind the next write position (d >= 1), linear interp */
static inline double delay_read(const double* buf, long len, long wp, double d)
{
    long di = (long)d;
    double frac = d - (double)di;
    long r0 = wp - di;
    if (r0 < 0) r0 += len;
    long r1 = r0 - 1;
    if (r1 < 0) r1 += len;
    return buf[r0] + frac * (buf[r1] - buf[r0]);
}

static inline double clamp_delay(double d, long len)
{
    if (d < 1.0) d = 1.0;
    if (d > (double)(len - 2)) d = (double)(len - 2);
    return d;
}

static inline double clamp_gain(double g)
{
    if (g > 0.999) g = 0.999;
    if (g < -0.999) g = -0.999;
    return g;
}

/* comb -- feedback comb with one-pole damping in the loop.
 * Inputs: signal, delay_samples, feedback (|fb| < 1), damp (0..1) */
static void pull_comb(dsp_node* node, long n)
{
    for (int k = 0; k < 4; k++)
        dsp_pull(node->in[k], n);
    double* sig  = node->in[0]->out;
    double* time = node->in[1]->out;
    double* fbk  = node->in[2]->out;
    double* damp = node->in[3]->out;
    double* out  = node->out;
    double* buf  = node->state.delay.buf;
    long len     = node->state.delay.buf_len;
    long wp      = node->state.delay.write_pos;
    double lp    = node->state.delay.lp;

    for (long i = 0; i < n; i++) {
        double dl = delay_read(buf, len, wp, clamp_delay(time[i], len));
        double dm = damp[i];
        if (dm < 0.0) dm = 0.0;
        if (dm > 1.0) dm = 1.0;
        lp = dl + dm * (lp - dl);
        double y = sig[i] + clamp_gain(fbk[i]) * lp;
        buf[wp] = y;
        out[i] = y;
        if (++wp >= len) wp = 0;
    }
    node->state.delay.write_pos = wp;
    node->state.delay.lp = lp;
}

/* allpass -- Schroeder allpass. Inputs: signal, delay_samples, gain (|g| < 1) */
static void pull_allpass(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    dsp_pull(node->in[2], n);
    double* sig  = node->in[0]->out;
    double* time = node->in[1]->out;
    double* gain = node->in[2]->out;
    double* out  = node->out;
    double* buf  = node->state.delay.buf;
    long len     = node->state.delay.buf_len;
    long wp      = node->state.delay.write_pos;

    for (long i = 0; i < n; i++) {
        double g = clamp_gain(gain[i]);
        double wd = delay_read(buf, len, wp, clamp_delay(time[i], len));
        double w = sig[i] + g * wd;
        buf[wp] = w;
        out[i] = wd - g * w;
        if (++wp >= len) wp = 0;
    }
    node->state.delay.write_pos = wp;
}

/* counter -- counts rising edges, wrapping at max (max <= 0: no wrap).
 * Outputs 0 until the first trigger, then 0, 1, 2, ... */
static void pull_counter(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    double* trig = node->in[0]->out;
    double* mx   = node->in[1]->out;
    double* out  = node->out;
    double count = node->state.counter.count;
    double prev  = node->state.counter.prev_trig;

    for (long i = 0; i < n; i++) {
        if (trig[i] > 0.0 && prev <= 0.0) {
            count += 1.0;
            double m = floor(mx[i]);
            if (m >= 1.0 && count >= m)
                count = 0.0;
        }
        prev = trig[i];
        out[i] = (count < 0.0) ? 0.0 : count;
    }
    node->state.counter.count = count;
    node->state.counter.prev_trig = prev;
}

/* --- host sample tables (channel 1, linear interpolation) --- */

/* Locks the node's table: samples, or NULL (then out is zeroed). */
static const float* table_lock(dsp_node* node, long* frames, long* stride, double* tsr)
{
    const dsp_table_host* h = node->state.table.host;
    *frames = 0; *stride = 1; *tsr = 0.0;
    const float* s = h->lock(node->state.table.handle, frames, stride, tsr);
    if (s && (*frames <= 0 || *stride <= 0)) {
        h->unlock(node->state.table.handle);
        s = NULL;
    }
    return s;
}

/* frame f in [0, frames), f1 the frame to interpolate towards */
static inline double table_lerp(const float* s, long stride, long f, long f1, double frac)
{
    double a = s[f * stride];
    return a + frac * ((double)s[f1 * stride] - a);
}

static void pull_peek(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    const double* x = node->in[0]->out;
    double* out = node->out;
    long frames, stride; double tsr;
    const float* s = table_lock(node, &frames, &stride, &tsr);
    if (!s) {
        memset(out, 0, n * sizeof(double));
        return;
    }
    double last = (double)(frames - 1);
    for (long i = 0; i < n; i++) {
        double p = x[i];
        if (!(p > 0.0)) p = 0.0;           /* also NaN */
        if (p > last) p = last;
        long f = (long)p;
        long f1 = f + 1 < frames ? f + 1 : f;
        out[i] = table_lerp(s, stride, f, f1, p - (double)f);
    }
    node->state.table.host->unlock(node->state.table.handle);
}

static void pull_wave(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    const double* x = node->in[0]->out;
    double* out = node->out;
    long frames, stride; double tsr;
    const float* s = table_lock(node, &frames, &stride, &tsr);
    if (!s) {
        memset(out, 0, n * sizeof(double));
        return;
    }
    for (long i = 0; i < n; i++) {
        double ph = x[i] - floor(x[i]);
        if (!(ph >= 0.0 && ph < 1.0)) ph = 0.0;  /* NaN, or rounding to 1 */
        double p = ph * (double)frames;
        long f = (long)p;
        if (f >= frames) f = frames - 1;
        long f1 = f + 1 < frames ? f + 1 : 0;
        out[i] = table_lerp(s, stride, f, f1, p - (double)f);
    }
    node->state.table.host->unlock(node->state.table.handle);
}

static void pull_play(dsp_node* node, long n)
{
    dsp_pull(node->in[0], n);
    dsp_pull(node->in[1], n);
    const double* trig = node->in[0]->out;
    const double* rate = node->in[1]->out;
    double* out = node->out;
    double pos = node->state.table.pos;
    double prev = node->state.table.prev_trig;
    long frames, stride; double tsr;
    const float* s = table_lock(node, &frames, &stride, &tsr);
    double k = (s && tsr > 0.0) ? tsr * node->state.table.inv_sr : 1.0;

    for (long i = 0; i < n; i++) {
        if (trig[i] > 0.0 && prev <= 0.0)
            pos = 0.0;
        prev = trig[i];
        if (s && pos >= 0.0 && pos < (double)frames) {
            long f = (long)pos;
            long f1 = f + 1 < frames ? f + 1 : f;
            out[i] = table_lerp(s, stride, f, f1, pos - (double)f);
            pos += rate[i] * k;
            if (pos < 0.0) pos = -1.0;      /* reversed past the start: stop */
        } else {
            out[i] = 0.0;
        }
    }
    if (s)
        node->state.table.host->unlock(node->state.table.handle);
    node->state.table.pos = pos;
    node->state.table.prev_trig = prev;
}

/* ---- op table for stateless ops ---- */

typedef struct {
    const char*    name;
    const char*    alias;     /* NULL if none */
    dsp_node_type  type;
    dsp_pull_fn    pull;
    int            n_inputs;
} dsp_op_entry;

static const dsp_op_entry dsp_op_table[] = {
    /* binary math */
    { "+",     "add",   DSP_ADD,    pull_add,      2 },
    { "-",     "sub",   DSP_SUB,    pull_sub,      2 },
    { "*",     "mul",   DSP_MUL,    pull_mul,      2 },
    { "/",     "div",   DSP_DIV,    pull_div,      2 },
    { "pow",   NULL,    DSP_POW,    pull_pow,      2 },
    { "min",   NULL,    DSP_MIN,    pull_min,      2 },
    { "max",   NULL,    DSP_MAX_OP, pull_max,      2 },
    { "mod",   NULL,    DSP_MOD,    pull_mod,      2 },
    /* comparison */
    { "gt",    NULL,    DSP_GT,     pull_gt,       2 },
    { "lt",    NULL,    DSP_LT,     pull_lt,       2 },
    { "gte",   NULL,    DSP_GTE,    pull_gte,      2 },
    { "lte",   NULL,    DSP_LTE,    pull_lte,      2 },
    { "eq",    NULL,    DSP_EQ,     pull_eq,       2 },
    { "neq",   NULL,    DSP_NEQ,    pull_neq,      2 },
    /* ternary math */
    { "clip",  NULL,    DSP_CLIP,   pull_clip,     3 },
    { "mix",   "lerp",  DSP_MIX,    pull_mix,      3 },
    /* unary math */
    { "neg",   NULL,    DSP_NEG,    pull_neg,      1 },
    { "abs",   NULL,    DSP_ABS,    pull_abs,      1 },
    { "sin",   NULL,    DSP_SIN,    pull_sin,      1 },
    { "cos",   NULL,    DSP_COS,    pull_cos,      1 },
    { "tanh",  NULL,    DSP_TANH,   pull_tanh_fn,  1 },
    { "exp",   NULL,    DSP_EXP,    pull_exp,      1 },
    { "log",   NULL,    DSP_LOG,    pull_log_fn,   1 },
    { "sqrt",  NULL,    DSP_SQRT,   pull_sqrt_fn,  1 },
    { "wrap",  NULL,    DSP_WRAP,   pull_wrap,     1 },
    { "fold",  NULL,    DSP_FOLD,   pull_fold,     1 },
    { "floor", NULL,    DSP_FLOOR,  pull_floor,    1 },
    { "ceil",  NULL,    DSP_CEIL,   pull_ceil,     1 },
    { "round", NULL,    DSP_ROUND,  pull_round,    1 },
    { "sign",  NULL,    DSP_SIGN,   pull_sign,     1 },
    { "db2a",  NULL,    DSP_DB2A,   pull_db2a,     1 },
    { "a2db",  NULL,    DSP_A2DB,   pull_a2db,     1 },
    { "mtof",  NULL,    DSP_MTOF,   pull_mtof,     1 },
    { "ftom",  NULL,    DSP_FTOM,   pull_ftom,     1 },
    { "tan",   NULL,    DSP_TAN,    pull_tan_fn,   1 },
    { "atan",  NULL,    DSP_ATAN,   pull_atan_fn,  1 },
    { "atan2", NULL,    DSP_ATAN2,  pull_atan2_fn, 2 },
    { "hypot", NULL,    DSP_HYPOT,  pull_hypot_fn, 2 },
};

#define DSP_OP_TABLE_LEN (sizeof(dsp_op_table) / sizeof(dsp_op_table[0]))

/* ---- stateful node table ---- */

/* init fills node state beyond the zeroed default; returns 0 on alloc failure */
typedef int (*dsp_init_fn)(dsp_node* nd, double sr, int idx);

typedef struct {
    const char*    name;
    dsp_node_type  type;
    dsp_pull_fn    pull;
    int            n_inputs;
    dsp_init_fn    init;      /* NULL if zeroed state suffices */
} dsp_stateful_entry;

#define GOLDEN 0x9E3779B97F4A7C15ULL

static int init_osc(dsp_node* nd, double sr, int idx)     { (void)idx; nd->state.osc.inv_sr = 1.0 / sr; return 1; }
static int init_sync(dsp_node* nd, double sr, int idx)    { (void)idx; nd->state.sync.inv_sr = 1.0 / sr; return 1; }
static int init_impulse(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.impulse.inv_sr = 1.0 / sr;
    nd->state.impulse.pending = 1;
    return 1;
}
static int init_noise(dsp_node* nd, double sr, int idx)
{
    (void)sr;
    nd->state.rng_state = 0x12345678ABCDEF01ULL ^ ((uint64_t)idx * GOLDEN);
    return 1;
}
static int init_pink(dsp_node* nd, double sr, int idx)
{
    (void)sr;
    nd->state.pink.rng = 0xABCDEF0123456789ULL ^ ((uint64_t)idx * GOLDEN);
    return 1;
}
static int init_brown(dsp_node* nd, double sr, int idx)
{
    (void)sr;
    nd->state.brown.rng = 0x0F1E2D3C4B5A6978ULL ^ ((uint64_t)idx * GOLDEN);
    return 1;
}
static int init_dust(dsp_node* nd, double sr, int idx)
{
    nd->state.dust.rng = 0x9876543210FEDCBAULL ^ ((uint64_t)idx * GOLDEN);
    nd->state.dust.inv_sr = 1.0 / sr;
    return 1;
}
static int init_decay(dsp_node* nd, double sr, int idx)   { (void)idx; nd->state.decay.inv_sr = 1.0 / sr; return 1; }
static int init_line(dsp_node* nd, double sr, int idx)    { (void)idx; nd->state.line.inv_sr = 1.0 / sr; return 1; }
static int init_ar(dsp_node* nd, double sr, int idx)      { (void)idx; nd->state.ar.inv_sr = 1.0 / sr; return 1; }
static int init_adsr(dsp_node* nd, double sr, int idx)    { (void)idx; nd->state.adsr.inv_sr = 1.0 / sr; return 1; }
static int init_slew(dsp_node* nd, double sr, int idx)    { (void)idx; nd->state.slew.inv_sr = 1.0 / sr; return 1; }
static int init_follow(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.follow.inv_sr = 1.0 / sr;
    nd->state.follow.last_atk = NAN;
    nd->state.follow.last_rel = NAN;
    return 1;
}
static int init_onepole(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.onepole.inv_sr = 1.0 / sr;
    nd->state.onepole.last_p = NAN;
    return 1;
}
static int init_svf(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.svf.inv_sr = 1.0 / sr;
    nd->state.svf.last_fc = NAN;
    nd->state.svf.last_q = NAN;
    return 1;
}
static int init_eq(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.eq.inv_sr = 1.0 / sr;
    nd->state.eq.last_fc = NAN;
    nd->state.eq.last_q = NAN;
    nd->state.eq.last_gain = NAN;
    return 1;
}
static int init_ladder(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    nd->state.ladder.inv_sr = 1.0 / sr;
    nd->state.ladder.last_fc = NAN;
    return 1;
}
static int init_delaybuf(dsp_node* nd, double sr, int idx)
{
    (void)idx;
    long max_delay = (long)(4.0 * sr);
    if (max_delay < 4) max_delay = 4;
    nd->state.delay.buf = (double*)DSP_ALLOC(max_delay * sizeof(double));
    if (!nd->state.delay.buf)
        return 0;
    memset(nd->state.delay.buf, 0, max_delay * sizeof(double));
    nd->state.delay.buf_len = max_delay;
    return 1;
}
static int init_counter(dsp_node* nd, double sr, int idx)
{
    (void)sr; (void)idx;
    nd->state.counter.count = -1.0;
    return 1;
}

static const dsp_stateful_entry dsp_stateful_table[] = {
    /* generators */
    { "sinosc",     DSP_SINOSC,     pull_sinosc,     1, init_osc },
    { "phasor",     DSP_PHASOR,     pull_phasor,     1, init_osc },
    { "noise",      DSP_NOISE,      pull_noise,      0, init_noise },
    { "pink",       DSP_PINK,       pull_pink,       0, init_pink },
    { "brown",      DSP_BROWN,      pull_brown,      0, init_brown },
    { "dust",       DSP_DUST,       pull_dust,       1, init_dust },
    { "tri",        DSP_TRI,        pull_tri,        1, init_osc },
    { "saw",        DSP_SAW,        pull_saw,        1, init_osc },
    { "pulse",      DSP_PULSE,      pull_pulse,      2, init_osc },
    { "sawbl",      DSP_SAWBL,      pull_sawbl,      1, init_osc },
    { "pulsebl",    DSP_PULSEBL,    pull_pulsebl,    2, init_osc },
    { "syncphasor", DSP_SYNCPHASOR, pull_syncphasor, 2, init_sync },
    { "impulse",    DSP_IMPULSE,    pull_impulse,    1, init_impulse },
    /* envelopes */
    { "decay",      DSP_DECAY,      pull_decay,      2, init_decay },
    { "line",       DSP_LINE,       pull_line,       2, init_line },
    { "ar",         DSP_AR,         pull_ar,         3, init_ar },
    { "adsr",       DSP_ADSR,       pull_adsr,       5, init_adsr },
    { "follow",     DSP_FOLLOW,     pull_follow,     3, init_follow },
    /* filters */
    { "onepole",    DSP_ONEPOLE,    pull_onepole,    2, init_onepole },
    { "hp1",        DSP_HP1,        pull_hp1,        2, init_onepole },
    { "lag",        DSP_LAG,        pull_lag,        2, init_onepole },
    { "slew",       DSP_SLEW,       pull_slew,       3, init_slew },
    { "svflp",      DSP_SVFLP,      pull_svflp,      3, init_svf },
    { "svfhp",      DSP_SVFHP,      pull_svfhp,      3, init_svf },
    { "svfbp",      DSP_SVFBP,      pull_svfbp,      3, init_svf },
    { "svfnotch",   DSP_SVFNOTCH,   pull_svfnotch,   3, init_svf },
    { "biquad",     DSP_BIQUAD,     pull_biquad,     6, NULL },
    { "peq",        DSP_PEQ,        pull_rbj,        4, init_eq },
    { "lowshelf",   DSP_LOWSHELF,   pull_rbj,        4, init_eq },
    { "highshelf",  DSP_HIGHSHELF,  pull_rbj,        4, init_eq },
    { "ladder",     DSP_LADDER,     pull_ladder,     3, init_ladder },
    /* delays */
    { "delay",      DSP_DELAY,      pull_delay,      2, init_delaybuf },
    { "delayf",     DSP_DELAYF,     pull_delayf,     2, init_delaybuf },
    { "delayc",     DSP_DELAYC,     pull_delayc,     2, init_delaybuf },
    { "comb",       DSP_COMB,       pull_comb,       4, init_delaybuf },
    { "allpass",    DSP_ALLPASS,    pull_allpass,    3, init_delaybuf },
    /* utilities */
    { "sah",        DSP_SAH,        pull_sah,        2, NULL },
    { "latch",      DSP_LATCH,      pull_latch,      1, NULL },
    { "counter",    DSP_COUNTER,    pull_counter,    2, init_counter },
};

#define DSP_STATEFUL_TABLE_LEN (sizeof(dsp_stateful_table) / sizeof(dsp_stateful_table[0]))

/* Mix the voice into a noise node's seed; voice 0 keeps the seed unchanged. */
static void seed_voice(dsp_node* nd, int voice)
{
    if (voice == 0) return;
    uint64_t v = (uint64_t)(unsigned)voice * 0xD1B54A32D192ED03ULL;
    uint64_t* r = NULL;
    switch (nd->type) {
    case DSP_NOISE: r = &nd->state.rng_state; break;
    case DSP_PINK:  r = &nd->state.pink.rng; break;
    case DSP_BROWN: r = &nd->state.brown.rng; break;
    case DSP_DUST:  r = &nd->state.dust.rng; break;
    default: return;
    }
    *r ^= v;
    if (*r == 0) *r = GOLDEN;   /* xorshift state must not be 0 */
}

static int is_table_node(dsp_node_type t)
{
    return t == DSP_PEEK || t == DSP_WAVE || t == DSP_PLAY;
}

static int node_has_delay_buf(dsp_node_type t)
{
    return t == DSP_DELAY || t == DSP_DELAYF || t == DSP_DELAYC ||
           t == DSP_COMB || t == DSP_ALLPASS;
}

/* ---- compiler helpers ---- */

static void set_err(char* err, int errlen, const char* fmt, ...)
{
    if (!err || errlen <= 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(err, errlen, fmt, ap);
    va_end(ap);
}

static int is_input_sym(const char* s)
{
    return s[0] == 'i' && s[1] == 'n' && isdigit((unsigned char)s[2]) && s[3] == '\0';
}

static int is_fb_sym(const char* s)
{
    return (strncmp(s, "fbread", 6) == 0 && s[6] >= '1' && s[6] <= '4' && s[7] == '\0') ||
           (strncmp(s, "fbwrite", 7) == 0 && s[7] >= '1' && s[7] <= '4' && s[8] == '\0');
}

/* keywords the compiler handles before any name lookup */
static int is_reserved(const char* s)
{
    static const char* kw[] = {
        "let", "param", "sr", "ms", "peek", "wave", "play",
        "dup", "swap", "pop", "drop", "over", "rot", "nip", "tuck", "dup2",
    };
    for (size_t i = 0; i < sizeof(kw) / sizeof(kw[0]); i++)
        if (strcmp(s, kw[i]) == 0) return 1;
    return is_input_sym(s) || is_fb_sym(s);
}

static int is_ident(const char* s)
{
    return isalpha((unsigned char)s[0]) || s[0] == '_';
}

static int is_voice_sym(const char* s)
{
    return strcmp(s, "voice") == 0 || strcmp(s, "voices") == 0;
}

/* names of stateless ops, stateful nodes and voice/voices */
static int is_builtin(const char* s)
{
    if (is_voice_sym(s))
        return 1;
    for (size_t i = 0; i < DSP_OP_TABLE_LEN; i++)
        if (strcmp(s, dsp_op_table[i].name) == 0 ||
            (dsp_op_table[i].alias && strcmp(s, dsp_op_table[i].alias) == 0))
            return 1;
    for (size_t i = 0; i < DSP_STATEFUL_TABLE_LEN; i++)
        if (strcmp(s, dsp_stateful_table[i].name) == 0)
            return 1;
    return 0;
}

static const dsp_param_decl* find_param_decl(const dsp_func_table* ft, const char* name)
{
    for (int i = 0; i < ft->param_count; i++)
        if (strcmp(ft->params[i].name, name) == 0)
            return &ft->params[i];
    return NULL;
}

/* ---- compiler ---- */

static dsp_param* find_param(const dsp_graph* g, const char* name);

/* returns NULL when the graph is full */
static dsp_param* add_param(dsp_graph* g, const char* name, double v, double sr)
{
    if (g->param_count >= DSP_MAX_PARAMS) return NULL;
    dsp_param* p = &g->params[g->param_count++];
    strcpy(p->name, name);
    atomic_init(&p->target, v);
    p->current = v;
    p->deflt = v;
    p->coeff = 1.0 - exp(-1.0 / (DSP_PARAM_SMOOTH_S * sr));
    return p;
}

/* one node per param; the compile loop has checked node capacity */
static dsp_node* param_node(dsp_graph* g, dsp_param* p)
{
    for (int i = 0; i < g->node_count; i++)
        if (g->nodes[i].type == DSP_PARAM && g->nodes[i].state.param.p == p)
            return &g->nodes[i];
    dsp_node* nd = &g->nodes[g->node_count++];
    nd->type = DSP_PARAM;
    nd->pull = pull_param;
    nd->n_inputs = 0;
    nd->state.param.p = p;
    return nd;
}

/* Fetch next token, popping tokenizer stack on end-of-body.
 * Leaving a function body discards the let bindings it made. */
static dsp_token tok_next_stacked(dsp_tokenizer* stack, int* depth,
                                  const int* scope_base, int* nbindings)
{
    while (*depth >= 0) {
        dsp_token tok = tok_next(&stack[*depth]);
        if (tok.type != TOK_END || *depth == 0)
            return tok;
        *nbindings = scope_base[*depth];
        (*depth)--;   /* pop finished function body, resume caller */
    }
    dsp_token end;
    memset(&end, 0, sizeof(end));
    end.type = TOK_END;
    return end;
}

dsp_graph* dsp_compile(const char* expr, double sr, long vs,
                       const dsp_func_table* funcs,
                       char* err, int errlen)
{
    return dsp_compile_ex(expr, sr, vs, funcs, NULL, err, errlen);
}

dsp_graph* dsp_compile_ex(const char* expr, double sr, long vs,
                          const dsp_func_table* funcs,
                          const dsp_compile_options* opts,
                          char* err, int errlen)
{
    const int voice = opts ? opts->voice : 0;
    const int voices = opts && opts->voices >= 1 ? opts->voices : 1;
    const dsp_table_host* tables = opts ? opts->tables : NULL;

    if (!expr || !expr[0]) {
        set_err(err, errlen, "empty expression");
        return NULL;
    }

    dsp_graph* g = (dsp_graph*)DSP_ALLOC(sizeof(dsp_graph));
    if (!g) {
        set_err(err, errlen, "allocation failed");
        return NULL;
    }
    memset(g, 0, sizeof(dsp_graph));
    g->sample_rate = sr;
    g->vector_size = vs;
    g->tables = tables;

    /* compile-time stack of node pointers */
    dsp_node* stack[DSP_MAX_NODES];
    int sp = 0;

    /* let binding table */
    #define DSP_MAX_BINDINGS 32
    struct { char name[64]; dsp_node* node; } bindings[DSP_MAX_BINDINGS];
    int nbindings = 0;

    dsp_tokenizer tok_stack[DSP_MAX_CALL_DEPTH];
    int scope_base[DSP_MAX_CALL_DEPTH];
    int tok_depth = 0;
    tok_init(&tok_stack[0], expr);
    scope_base[0] = 0;

    #define NEXT_TOKEN() tok_next_stacked(tok_stack, &tok_depth, scope_base, &nbindings)

    /* a keyword's name tokens must come from the keyword's own def body */
    #define NEXT_NAME_TOKEN(dst, depth, kw) do { \
        (dst) = NEXT_TOKEN(); \
        if (tok_depth < (depth)) { \
            set_err(err, errlen, "'%s' at end of def body: name must be in the same body", (kw)); \
            goto fail; \
        } \
    } while(0)

    #define PUSH_NODE(nd) do { \
        if (sp >= DSP_MAX_NODES) { \
            set_err(err, errlen, "stack overflow"); \
            goto fail; \
        } \
        stack[sp++] = (nd); \
    } while(0)

    #define POP_NODE(dst) do { \
        if (sp <= 0) { \
            set_err(err, errlen, "stack underflow at '%s'", tok.symbol); \
            goto fail; \
        } \
        (dst) = stack[--sp]; \
    } while(0)

    #define NEED(k) do { \
        if (sp < (k)) { \
            set_err(err, errlen, "stack underflow at '%s'", tok.symbol); \
            goto fail; \
        } \
    } while(0)

    #define BIND(nm, nd) do { \
        if (nbindings >= DSP_MAX_BINDINGS) { \
            set_err(err, errlen, "too many let bindings (max %d)", DSP_MAX_BINDINGS); \
            goto fail; \
        } \
        strncpy(bindings[nbindings].name, (nm), 63); \
        bindings[nbindings].name[63] = '\0'; \
        bindings[nbindings].node = (nd); \
        nbindings++; \
    } while(0)

    /* every token allocates at most one node; the loop checks capacity first */
    #define ALLOC_NODE() (&g->nodes[g->node_count++])

    /* header params exist before the first token, so order does not matter */
    if (funcs) {
        for (int i = 0; i < funcs->param_count; i++) {
            dsp_param* p = add_param(g, funcs->params[i].name, funcs->params[i].deflt, sr);
            if (!p) {
                set_err(err, errlen, "too many params (max %d)", DSP_MAX_PARAMS);
                goto fail;
            }
            p->header = 1;
        }
    }

    for (;;) {
        dsp_token tok = NEXT_TOKEN();

        if (tok.type == TOK_END)
            break;

        if (g->node_count >= DSP_MAX_NODES) {
            set_err(err, errlen, "too many nodes (max %d)", DSP_MAX_NODES);
            goto fail;
        }

        if (tok.type == TOK_NUMBER) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_CONST;
            nd->pull = pull_const;
            nd->n_inputs = 0;
            nd->state.constant = tok.number;
            PUSH_NODE(nd);
            continue;
        }

        /* TOK_SYMBOL */
        const char* sym = tok.symbol;

        /* input references: in1..in8 */
        if (is_input_sym(sym)) {
            int idx = sym[2] - '1';  /* in1 -> 0, in2 -> 1, etc. */
            if (idx < 0 || idx > 7) {
                set_err(err, errlen, "invalid input '%s' (use in1..in8)", sym);
                goto fail;
            }
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_INPUT;
            nd->pull = pull_input;
            nd->n_inputs = 0;
            nd->state.inlet_idx = idx;
            PUSH_NODE(nd);
            continue;
        }

        /* feedback read: fbread1..fbread4 */
        if (strncmp(sym, "fbread", 6) == 0 && is_fb_sym(sym)) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_FBREAD;
            nd->pull = pull_fbread;
            nd->n_inputs = 0;
            nd->state.fb.bus_idx = sym[6] - '1';
            PUSH_NODE(nd);
            continue;
        }

        /* feedback write: fbwrite1..fbwrite4 (sink: pops 1, pushes 0) */
        if (strncmp(sym, "fbwrite", 7) == 0 && is_fb_sym(sym)) {
            int bus = sym[7] - '1';
            for (int i = 0; i < g->fb_writer_count; i++) {
                if (g->fb_writers[i]->state.fb.bus_idx == bus) {
                    set_err(err, errlen, "'%s' used more than once", sym);
                    goto fail;
                }
            }
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_FBWRITE;
            nd->pull = pull_fbwrite;
            nd->n_inputs = 1;
            nd->state.fb.bus_idx = bus;
            POP_NODE(nd->in[0]);
            /* register as fb writer -- don't push on stack (it's a sink) */
            g->fb_writers[g->fb_writer_count++] = nd;
            continue;
        }

        /* compile-time stack manipulation (no nodes allocated) */
        if (strcmp(sym, "dup") == 0) {
            NEED(1);
            dsp_node* top = stack[sp - 1];
            PUSH_NODE(top);
            continue;
        }
        if (strcmp(sym, "swap") == 0) {
            NEED(2);
            dsp_node* tmp = stack[sp - 1];
            stack[sp - 1] = stack[sp - 2];
            stack[sp - 2] = tmp;
            continue;
        }
        if (strcmp(sym, "pop") == 0 || strcmp(sym, "drop") == 0) {
            NEED(1);
            sp--;
            continue;
        }
        if (strcmp(sym, "over") == 0) {
            NEED(2);
            dsp_node* second = stack[sp - 2];
            PUSH_NODE(second);
            continue;
        }
        if (strcmp(sym, "rot") == 0) {
            NEED(3);
            /* a b c -> b c a */
            dsp_node* a = stack[sp - 3];
            stack[sp - 3] = stack[sp - 2];
            stack[sp - 2] = stack[sp - 1];
            stack[sp - 1] = a;
            continue;
        }
        if (strcmp(sym, "nip") == 0) {
            /* a b -> b */
            NEED(2);
            stack[sp - 2] = stack[sp - 1];
            sp--;
            continue;
        }
        if (strcmp(sym, "tuck") == 0) {
            /* a b -> b a b */
            NEED(2);
            dsp_node* a = stack[sp - 2];
            dsp_node* b = stack[sp - 1];
            stack[sp - 2] = b;
            stack[sp - 1] = a;
            PUSH_NODE(b);
            continue;
        }
        if (strcmp(sym, "dup2") == 0) {
            /* a b -> a b a b ("2dup" would tokenize as 2 dup) */
            NEED(2);
            dsp_node* a = stack[sp - 2];
            dsp_node* b = stack[sp - 1];
            PUSH_NODE(a);
            PUSH_NODE(b);
            continue;
        }

        /* let bindings: <expr> let <name>  OR  <exprs> let | n1 n2 ... | */
        if (strcmp(sym, "let") == 0) {
            int kw_depth = tok_depth;
            dsp_token peek;
            NEXT_NAME_TOKEN(peek, kw_depth, "let");

            if (peek.type == TOK_SYMBOL && strcmp(peek.symbol, "|") == 0) {
                /* multi-name: let | name1 name2 ... | */
                while (1) {
                    dsp_token name_tok;
                    NEXT_NAME_TOKEN(name_tok, kw_depth, "let");
                    if (name_tok.type == TOK_SYMBOL && strcmp(name_tok.symbol, "|") == 0)
                        break;
                    if (name_tok.type != TOK_SYMBOL || !is_ident(name_tok.symbol)) {
                        set_err(err, errlen, "'let |' expected name or '|'");
                        goto fail;
                    }
                    if (is_reserved(name_tok.symbol)) {
                        set_err(err, errlen, "'%s' is reserved", name_tok.symbol);
                        goto fail;
                    }
                    if (sp < 1) {
                        set_err(err, errlen, "stack underflow at 'let'");
                        goto fail;
                    }
                    BIND(name_tok.symbol, stack[--sp]);
                }
            } else {
                /* single-name: let <name> */
                if (peek.type != TOK_SYMBOL || !is_ident(peek.symbol)) {
                    set_err(err, errlen, "'let' must be followed by a name");
                    goto fail;
                }
                if (is_reserved(peek.symbol)) {
                    set_err(err, errlen, "'%s' is reserved", peek.symbol);
                    goto fail;
                }
                if (sp < 1) {
                    set_err(err, errlen, "stack underflow at 'let'");
                    goto fail;
                }
                BIND(peek.symbol, stack[--sp]);
            }
            continue;
        }

        /* named runtime parameter: <default> param <name> -- pushes and binds it */
        if (strcmp(sym, "param") == 0) {
            int kw_depth = tok_depth;
            dsp_token name_tok;
            NEXT_NAME_TOKEN(name_tok, kw_depth, "param");
            if (name_tok.type != TOK_SYMBOL || !is_ident(name_tok.symbol)) {
                set_err(err, errlen, "'param' must be followed by a name");
                goto fail;
            }
            const char* pname = name_tok.symbol;
            if (is_reserved(pname)) {
                set_err(err, errlen, "'%s' is reserved", pname);
                goto fail;
            }
            if (strlen(pname) >= DSP_PARAM_NAME_LEN) {
                set_err(err, errlen, "param name too long (max %d chars)", DSP_PARAM_NAME_LEN - 1);
                goto fail;
            }
            dsp_node* dn;
            POP_NODE(dn);
            if (dn->type != DSP_CONST) {
                set_err(err, errlen, "param '%s': default must be a number", pname);
                goto fail;
            }
            double v = dn->state.constant;

            dsp_param* p = find_param(g, pname);
            if (p && p->deflt != v) {
                set_err(err, errlen, "param '%s' redeclared with a different default", pname);
                goto fail;
            }
            if (!p && !(p = add_param(g, pname, v, sr))) {
                set_err(err, errlen, "too many params (max %d)", DSP_MAX_PARAMS);
                goto fail;
            }
            dsp_node* pn = param_node(g, p);
            BIND(pname, pn);
            PUSH_NODE(pn);
            continue;
        }

        /* sample rate constant */
        if (strcmp(sym, "sr") == 0) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_CONST;
            nd->pull = pull_const;
            nd->n_inputs = 0;
            nd->state.constant = sr;
            PUSH_NODE(nd);
            continue;
        }

        /* host tables: <index> peek <name>, <phase> wave <name>, <trig> <rate> play <name> */
        if (strcmp(sym, "peek") == 0 || strcmp(sym, "wave") == 0 || strcmp(sym, "play") == 0) {
            char kw[8];
            strcpy(kw, sym);
            int kw_depth = tok_depth;
            dsp_token name_tok;
            NEXT_NAME_TOKEN(name_tok, kw_depth, kw);
            if (name_tok.type != TOK_SYMBOL || !is_ident(name_tok.symbol)) {
                set_err(err, errlen, "'%s' must be followed by a table name", kw);
                goto fail;
            }
            if (!tables) {
                set_err(err, errlen, "'%s': no sample tables in this context", kw);
                goto fail;
            }
            dsp_node* nd = ALLOC_NODE();
            nd->type = kw[0] == 'p' ? (kw[1] == 'e' ? DSP_PEEK : DSP_PLAY) : DSP_WAVE;
            nd->pull = nd->type == DSP_PEEK ? pull_peek : nd->type == DSP_WAVE ? pull_wave : pull_play;
            nd->n_inputs = nd->type == DSP_PLAY ? 2 : 1;
            nd->state.table.host = tables;
            nd->state.table.pos = -1.0;
            nd->state.table.inv_sr = 1.0 / sr;
            nd->state.table.handle = tables->acquire(tables->host, name_tok.symbol);
            if (!nd->state.table.handle) {
                set_err(err, errlen, "'%s': cannot use table '%s'", kw, name_tok.symbol);
                goto fail;
            }
            for (int k = nd->n_inputs - 1; k >= 0; k--)
                POP_NODE(nd->in[k]);
            PUSH_NODE(nd);
            continue;
        }

        /* milliseconds -> samples */
        if (strcmp(sym, "ms") == 0) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_MS;
            nd->pull = pull_ms;
            nd->n_inputs = 1;
            nd->state.constant = sr * 0.001;
            POP_NODE(nd->in[0]);
            PUSH_NODE(nd);
            continue;
        }

        /* let bindings shadow functions and builtins (reverse order for shadowing).
         * Lexical: a def body sees only its own bindings, not its caller's. */
        int bound = 0;
        for (int bi = nbindings - 1; bi >= scope_base[tok_depth]; bi--) {
            if (strcmp(sym, bindings[bi].name) == 0) {
                PUSH_NODE(bindings[bi].node);
                bound = 1;
                break;
            }
        }
        if (bound) continue;

        /* compile-time functions shadow builtins */
        if (funcs) {
            for (int fi = 0; fi < funcs->count; fi++) {
                if (strcmp(sym, funcs->funcs[fi].name) == 0) {
                    if (tok_depth >= DSP_MAX_CALL_DEPTH - 1) {
                        set_err(err, errlen, "function call too deep (max %d)", DSP_MAX_CALL_DEPTH);
                        goto fail;
                    }
                    tok_depth++;
                    scope_base[tok_depth] = nbindings;
                    tok_init(&tok_stack[tok_depth], funcs->funcs[fi].body);
                    bound = 1;
                    break;
                }
            }
        }
        if (bound) continue;

        /* voice index and voice count from the compile options. Builtins, not
         * keywords: a let or def named voice (as in older patches) wins. */
        if (is_voice_sym(sym)) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = DSP_CONST;
            nd->pull = pull_const;
            nd->n_inputs = 0;
            nd->state.constant = (double)(sym[5] == 's' ? voices : voice);
            PUSH_NODE(nd);
            continue;
        }

        /* stateless ops */
        const dsp_op_entry* op = NULL;
        for (int ti = 0; ti < (int)DSP_OP_TABLE_LEN; ti++) {
            const dsp_op_entry* e = &dsp_op_table[ti];
            if (strcmp(sym, e->name) == 0 || (e->alias && strcmp(sym, e->alias) == 0)) {
                op = e;
                break;
            }
        }
        if (op) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = op->type;
            nd->pull = op->pull;
            nd->n_inputs = op->n_inputs;
            for (int k = op->n_inputs - 1; k >= 0; k--)
                POP_NODE(nd->in[k]);
            PUSH_NODE(nd);
            continue;
        }

        /* stateful nodes */
        const dsp_stateful_entry* se = NULL;
        for (int ti = 0; ti < (int)DSP_STATEFUL_TABLE_LEN; ti++) {
            if (strcmp(sym, dsp_stateful_table[ti].name) == 0) {
                se = &dsp_stateful_table[ti];
                break;
            }
        }
        if (se) {
            dsp_node* nd = ALLOC_NODE();
            nd->type = se->type;
            nd->pull = se->pull;
            nd->n_inputs = se->n_inputs;
            if (se->init && !se->init(nd, sr, g->node_count)) {
                set_err(err, errlen, "'%s' buffer allocation failed", sym);
                goto fail;
            }
            seed_voice(nd, voice);
            for (int k = se->n_inputs - 1; k >= 0; k--)
                POP_NODE(nd->in[k]);
            PUSH_NODE(nd);
            continue;
        }

        /* header params resolve last: a let, def or builtin wins */
        if (funcs && find_param_decl(funcs, sym)) {
            PUSH_NODE(param_node(g, find_param(g, sym)));
            continue;
        }

        set_err(err, errlen, "unknown token '%s'", sym);
        goto fail;
    }

    #undef NEXT_TOKEN
    #undef NEXT_NAME_TOKEN
    #undef PUSH_NODE
    #undef POP_NODE
    #undef NEED
    #undef BIND
    #undef ALLOC_NODE

    /* multi-output: expression may leave 1..DSP_MAX_OUTPUTS values on stack */
    if (sp < 1) {
        set_err(err, errlen, "expression leaves nothing on stack");
        goto fail;
    }
    if (sp > DSP_MAX_OUTPUTS) {
        set_err(err, errlen, "expression leaves %d values on stack (max %d)", sp, DSP_MAX_OUTPUTS);
        goto fail;
    }

    g->num_roots = sp;
    for (int i = 0; i < sp; i++)
        g->root[i] = stack[i];

    /* constant folding: collapse pure math nodes with all-constant inputs */
    for (int i = 0; i < g->node_count; i++) {
        dsp_node* nd = &g->nodes[i];
        if (nd->type == DSP_CONST || nd->n_inputs == 0)
            continue;

        /* check all inputs are constant */
        int all_const = 1;
        for (int k = 0; k < nd->n_inputs; k++) {
            if (nd->in[k]->type != DSP_CONST) { all_const = 0; break; }
        }
        if (!all_const) continue;

        double a = (nd->n_inputs >= 1) ? nd->in[0]->state.constant : 0.0;
        double b = (nd->n_inputs >= 2) ? nd->in[1]->state.constant : 0.0;
        double c = (nd->n_inputs >= 3) ? nd->in[2]->state.constant : 0.0;
        double result;

        switch (nd->type) {
        /* binary math */
        case DSP_ADD:    result = a + b; break;
        case DSP_SUB:    result = a - b; break;
        case DSP_MUL:    result = a * b; break;
        case DSP_DIV:    result = (b != 0.0) ? a / b : 0.0; break;
        case DSP_POW:    result = pow(a, b); break;
        case DSP_MIN:    result = (a < b) ? a : b; break;
        case DSP_MAX_OP: result = (a > b) ? a : b; break;
        case DSP_MOD:    result = (b != 0.0) ? fmod(a, b) : 0.0; break;
        case DSP_ATAN2:  result = atan2(a, b); break;
        case DSP_HYPOT:  result = hypot(a, b); break;
        /* comparison */
        case DSP_GT:     result = (a >  b) ? 1.0 : 0.0; break;
        case DSP_LT:     result = (a <  b) ? 1.0 : 0.0; break;
        case DSP_GTE:    result = (a >= b) ? 1.0 : 0.0; break;
        case DSP_LTE:    result = (a <= b) ? 1.0 : 0.0; break;
        case DSP_EQ:     result = (a == b) ? 1.0 : 0.0; break;
        case DSP_NEQ:    result = (a != b) ? 1.0 : 0.0; break;
        /* ternary math */
        case DSP_CLIP: { double v = a; if (v < b) v = b; if (v > c) v = c; result = v; break; }
        case DSP_MIX:    result = a + (b - a) * c; break;
        /* unary math */
        case DSP_NEG:    result = -a; break;
        case DSP_ABS:    result = fabs(a); break;
        case DSP_SIN:    result = sin(a); break;
        case DSP_COS:    result = cos(a); break;
        case DSP_TAN:    result = tan(a); break;
        case DSP_ATAN:   result = atan(a); break;
        case DSP_TANH:   result = tanh(a); break;
        case DSP_EXP:    result = exp(a); break;
        case DSP_LOG:    result = (a > 0.0) ? log(a) : 0.0; break;
        case DSP_SQRT:   result = (a >= 0.0) ? sqrt(a) : 0.0; break;
        case DSP_WRAP:   result = a - floor(a); break;
        case DSP_FOLD:   { double v = a - floor(a); v *= 2.0; if (v > 1.0) v = 2.0 - v; result = v; break; }
        case DSP_FLOOR:  result = floor(a); break;
        case DSP_CEIL:   result = ceil(a); break;
        case DSP_ROUND:  result = round(a); break;
        case DSP_SIGN:   result = (a > 0.0) ? 1.0 : (a < 0.0) ? -1.0 : 0.0; break;
        case DSP_DB2A:   result = pow(10.0, a / 20.0); break;
        case DSP_A2DB:   { double v = fabs(a); result = (v > 0.0) ? 20.0 * log10(v) : -120.0; break; }
        case DSP_MTOF:   result = 440.0 * pow(2.0, (a - 69.0) / 12.0); break;
        case DSP_FTOM:   result = (a > 0.0) ? 69.0 + 12.0 * log2(a / 440.0) : 0.0; break;
        case DSP_MS:     result = a * nd->state.constant; break;
        default:         continue; /* stateful node -- skip */
        }

        nd->type = DSP_CONST;
        nd->pull = pull_const;
        nd->state.constant = result;
        nd->n_inputs = 0;
    }

    /* allocate all output buffers in a single pool */
    long pool_size = (long)g->node_count * vs;
    g->buffer_pool = (double*)DSP_ALLOC(pool_size * sizeof(double));
    if (!g->buffer_pool) {
        set_err(err, errlen, "buffer pool allocation failed");
        goto fail;
    }
    memset(g->buffer_pool, 0, pool_size * sizeof(double));

    /* assign each node its buffer slice (except DSP_INPUT, which uses zero-copy) */
    for (int i = 0; i < g->node_count; i++) {
        if (g->nodes[i].type == DSP_INPUT) {
            g->nodes[i].out = NULL; /* set per-block */
        } else {
            g->nodes[i].out = g->buffer_pool + (long)i * vs;
        }
    }

    /* allocate feedback bus buffers for every bus that is read or written */
    for (int i = 0; i < g->node_count; i++) {
        dsp_node_type t = g->nodes[i].type;
        if (t != DSP_FBREAD && t != DSP_FBWRITE)
            continue;
        int bus = g->nodes[i].state.fb.bus_idx;
        if (!g->fb_bufs[bus]) {
            g->fb_bufs[bus] = (double*)DSP_ALLOC(vs * sizeof(double));
            if (!g->fb_bufs[bus]) {
                set_err(err, errlen, "feedback bus buffer allocation failed");
                goto fail;
            }
            memset(g->fb_bufs[bus], 0, vs * sizeof(double));
        }
    }

    return g;

fail:
    dsp_graph_free(g);
    return NULL;
}

/* ---- process ---- */

void dsp_graph_process(dsp_graph* g,
                       double** ins, long numins,
                       double** outs, long numouts, long n)
{
    if (!g || g->num_roots < 1) return;

    /* clamp n to vector_size (buffers are sized to vector_size) */
    if (n > g->vector_size) n = g->vector_size;

    /* reset visited flags */
    for (int i = 0; i < g->node_count; i++)
        g->nodes[i].visited = 0;

    /* point DSP_INPUT nodes at Max inlet buffers (zero-copy) */
    for (int i = 0; i < g->node_count; i++) {
        if (g->nodes[i].type == DSP_INPUT) {
            int idx = g->nodes[i].state.inlet_idx;
            if (idx < numins && ins[idx]) {
                g->nodes[i].out = ins[idx];
            } else {
                /* input not connected -- use a zeroed buffer from the pool */
                g->nodes[i].out = g->buffer_pool + (long)i * g->vector_size;
                memset(g->nodes[i].out, 0, n * sizeof(double));
            }
        }
    }

    /* pre-fill fbread nodes from feedback bus buffers (previous block's data) */
    for (int i = 0; i < g->node_count; i++) {
        if (g->nodes[i].type == DSP_FBREAD) {
            int bus = g->nodes[i].state.fb.bus_idx;
            if (g->fb_bufs[bus]) {
                memcpy(g->nodes[i].out, g->fb_bufs[bus], n * sizeof(double));
            }
        }
    }

    /* pull each root */
    for (int r = 0; r < g->num_roots; r++) {
        dsp_pull(g->root[r], n);
    }

    /* pull feedback writers (they may not be on any root's path) */
    for (int i = 0; i < g->fb_writer_count; i++) {
        dsp_pull(g->fb_writers[i], n);
    }

    /* copy fbwrite outputs to feedback bus buffers for next block */
    for (int i = 0; i < g->fb_writer_count; i++) {
        int bus = g->fb_writers[i]->state.fb.bus_idx;
        if (g->fb_bufs[bus]) {
            memcpy(g->fb_bufs[bus], g->fb_writers[i]->out, n * sizeof(double));
        }
    }

    /* copy root outputs to outlets */
    for (long ch = 0; ch < numouts; ch++) {
        if (!outs[ch]) continue;
        if (ch < g->num_roots && g->root[ch] && g->root[ch]->out) {
            memcpy(outs[ch], g->root[ch]->out, n * sizeof(double));
        } else {
            memset(outs[ch], 0, n * sizeof(double));
        }
    }
}

/* ---- free ---- */

void dsp_graph_free(dsp_graph* g)
{
    if (!g) return;
    /* free delay buffers, release host tables */
    for (int i = 0; i < g->node_count; i++) {
        dsp_node* nd = &g->nodes[i];
        if (node_has_delay_buf(nd->type) && nd->state.delay.buf)
            DSP_FREE(nd->state.delay.buf);
        if (is_table_node(nd->type) && nd->state.table.handle)
            nd->state.table.host->release(nd->state.table.host->host, nd->state.table.handle);
    }
    /* free feedback bus buffers */
    for (int i = 0; i < DSP_MAX_FB_BUSES; i++) {
        if (g->fb_bufs[i])
            DSP_FREE(g->fb_bufs[i]);
    }
    if (g->buffer_pool)
        DSP_FREE(g->buffer_pool);
    DSP_FREE(g);
}

/* ---- runtime parameters ---- */

static dsp_param* find_param(const dsp_graph* g, const char* name)
{
    for (int i = 0; i < g->param_count; i++)
        if (strcmp(g->params[i].name, name) == 0)
            return (dsp_param*)&g->params[i];
    return NULL;
}

int dsp_graph_set_param(dsp_graph* g, const char* name, double value)
{
    if (!g || !name) return 0;
    dsp_param* p = find_param(g, name);
    if (!p) return 0;
    atomic_store_explicit(&p->target, value, memory_order_relaxed);
    p->user_set = 1;
    return 1;
}

static void reset_one(dsp_param* p)
{
    atomic_store_explicit(&p->target, p->deflt, memory_order_relaxed);
    p->user_set = 0;
}

int dsp_graph_reset_param(dsp_graph* g, const char* name, double* deflt)
{
    if (!g || !name) return 0;
    dsp_param* p = find_param(g, name);
    if (!p) return 0;
    reset_one(p);
    if (deflt) *deflt = p->deflt;
    return 1;
}

int dsp_graph_reset_params(dsp_graph* g)
{
    if (!g) return 0;
    for (int i = 0; i < g->param_count; i++)
        reset_one(&g->params[i]);
    return g->param_count;
}

void dsp_graph_inherit_params(dsp_graph* dst, const dsp_graph* src)
{
    if (!dst || !src) return;
    for (int i = 0; i < dst->param_count; i++) {
        dsp_param* d = &dst->params[i];
        dsp_param* s = find_param(src, d->name);
        if (!s || (s->deflt != d->deflt && !(d->header && s->user_set)))
            continue;
        /* src->current belongs to the audio thread; start from the target */
        double v = atomic_load_explicit(&s->target, memory_order_relaxed);
        atomic_store_explicit(&d->target, v, memory_order_relaxed);
        d->current = v;
        d->user_set = s->user_set;
    }
}

/* ---- graph slot (message thread <-> audio thread hand-off) ---- */

void dsp_slot_init(dsp_graph_slot* s)
{
    atomic_init(&s->live, NULL);
    atomic_init(&s->epoch, 0u);
}

dsp_graph* dsp_slot_get(dsp_graph_slot* s)
{
    return atomic_load(&s->live);
}

dsp_graph* dsp_slot_exchange(dsp_graph_slot* s, dsp_graph* g)
{
    return atomic_exchange(&s->live, g);
}

void dsp_slot_replace(dsp_graph_slot* s, dsp_graph* g)
{
    dsp_slot_retire(s, dsp_slot_exchange(s, g));
}

void dsp_slot_retire(dsp_graph_slot* s, dsp_graph* old)
{
    if (!old) return;
    /* A block that loaded old started (odd epoch) before the exchange. If the
     * epoch read here is odd, wait for it to change: that block has ended.
     * Later blocks load the new graph. Waiting on "not busy" instead can
     * starve when blocks run back to back. */
    unsigned e = atomic_load(&s->epoch);
    if (e & 1u)
        while (atomic_load(&s->epoch) == e)
            ;
    dsp_graph_free(old);
}

int dsp_slot_process(dsp_graph_slot* s,
                     double** ins, long numins,
                     double** outs, long numouts, long n)
{
    atomic_fetch_add(&s->epoch, 1u);       /* odd: in a block */
    dsp_graph* g = atomic_load(&s->live);
    if (g)
        dsp_graph_process(g, ins, numins, outs, numouts, n);
    atomic_fetch_add(&s->epoch, 1u);       /* even: done */
    return g != NULL;
}

/* ---- function table management ---- */

void dsp_func_table_init(dsp_func_table* ft)
{
    if (!ft) return;
    ft->count = 0;
    memset(ft->funcs, 0, sizeof(ft->funcs));
    ft->param_count = 0;
    memset(ft->params, 0, sizeof(ft->params));
}

/* def param <name> <number>: declare a header param, or replace its default */
static int define_param(dsp_func_table* ft, const char* body, char* err, int errlen)
{
    dsp_tokenizer t;
    tok_init(&t, body);
    dsp_token nt = tok_next(&t);
    dsp_token vt = tok_next(&t);
    dsp_token et = tok_next(&t);
    if (nt.type != TOK_SYMBOL || !is_ident(nt.symbol) ||
        vt.type != TOK_NUMBER || et.type != TOK_END) {
        set_err(err, errlen, "def param: expected '<name> <number>'");
        return 0;
    }
    if (!isfinite(vt.number)) { /* dsp_func_table_text could not print it back */
        set_err(err, errlen, "def param: default must be finite");
        return 0;
    }
    const char* name = nt.symbol;
    if (is_reserved(name)) {
        set_err(err, errlen, "'%s' is reserved", name);
        return 0;
    }
    if (is_builtin(name)) {
        set_err(err, errlen, "'%s' is a builtin", name);
        return 0;
    }
    if (strlen(name) >= DSP_PARAM_NAME_LEN) {
        set_err(err, errlen, "param name too long (max %d chars)", DSP_PARAM_NAME_LEN - 1);
        return 0;
    }
    for (int i = 0; i < ft->count; i++) {
        if (strcmp(ft->funcs[i].name, name) == 0) {
            set_err(err, errlen, "'%s' is already a def", name);
            return 0;
        }
    }
    for (int i = 0; i < ft->param_count; i++) {
        if (strcmp(ft->params[i].name, name) == 0) {
            ft->params[i].deflt = vt.number;
            return 1;
        }
    }
    if (ft->param_count >= DSP_MAX_PARAMS) {
        set_err(err, errlen, "too many params (max %d)", DSP_MAX_PARAMS);
        return 0;
    }
    strcpy(ft->params[ft->param_count].name, name);
    ft->params[ft->param_count].deflt = vt.number;
    ft->param_count++;
    return 1;
}

int dsp_func_define(dsp_func_table* ft, const char* name, const char* body,
                    char* err, int errlen)
{
    if (!ft || !name || !body) return 0;

    if (strcmp(name, "param") == 0)
        return define_param(ft, body, err, errlen);

    if (is_reserved(name)) {
        set_err(err, errlen, "'%s' is reserved", name);
        return 0;
    }
    if (find_param_decl(ft, name)) {
        set_err(err, errlen, "'%s' is already a param", name);
        return 0;
    }

    /* validate lengths */
    if (strlen(name) >= DSP_FUNC_NAME_LEN) {
        set_err(err, errlen, "function name too long (max %d chars)", DSP_FUNC_NAME_LEN - 1);
        return 0;
    }
    if (strlen(body) >= DSP_FUNC_BODY_LEN) {
        set_err(err, errlen, "function body too long (max %d chars)", DSP_FUNC_BODY_LEN - 1);
        return 0;
    }

    /* check if name already exists -- overwrite */
    for (int i = 0; i < ft->count; i++) {
        if (strcmp(ft->funcs[i].name, name) == 0) {
            strncpy(ft->funcs[i].body, body, DSP_FUNC_BODY_LEN - 1);
            ft->funcs[i].body[DSP_FUNC_BODY_LEN - 1] = '\0';
            return 1;
        }
    }

    if (ft->count >= DSP_MAX_FUNCTIONS) {
        set_err(err, errlen, "too many functions (max %d)", DSP_MAX_FUNCTIONS);
        return 0;
    }

    strncpy(ft->funcs[ft->count].name, name, DSP_FUNC_NAME_LEN - 1);
    ft->funcs[ft->count].name[DSP_FUNC_NAME_LEN - 1] = '\0';
    strncpy(ft->funcs[ft->count].body, body, DSP_FUNC_BODY_LEN - 1);
    ft->funcs[ft->count].body[DSP_FUNC_BODY_LEN - 1] = '\0';
    ft->count++;
    return 1;
}

int dsp_func_undef(dsp_func_table* ft, const char* name)
{
    if (!ft || !name) return 0;
    for (int i = 0; i < ft->count; i++) {
        if (strcmp(ft->funcs[i].name, name) == 0) {
            /* shift remaining entries down */
            for (int j = i; j < ft->count - 1; j++)
                ft->funcs[j] = ft->funcs[j + 1];
            ft->count--;
            return 1;
        }
    }
    for (int i = 0; i < ft->param_count; i++) {
        if (strcmp(ft->params[i].name, name) == 0) {
            for (int j = i; j < ft->param_count - 1; j++)
                ft->params[j] = ft->params[j + 1];
            ft->param_count--;
            return 1;
        }
    }
    return 0;
}

void dsp_func_clear(dsp_func_table* ft)
{
    if (!ft) return;
    ft->count = 0;
    ft->param_count = 0;
}

/* One "def ..." line, s at its first non-blank byte. Returns 1, or 0 with err set. */
static int load_def_line(dsp_func_table* ft, const char* s, const char* line_end,
                         int lineno, char* err, int errlen)
{
    /* expect "def <name> <body...>" */
    if (line_end - s < 3 || strncmp(s, "def", 3) != 0 ||
        (line_end - s > 3 && !isspace((unsigned char)s[3]))) {
        set_err(err, errlen, "line %d: expected 'def', got '%.*s'",
                lineno, (int)(line_end - s > 20 ? 20 : line_end - s), s);
        return 0;
    }

    s += 3;
    while (s < line_end && isspace((unsigned char)*s))
        s++;

    /* extract name */
    const char* name_start = s;
    while (s < line_end && !isspace((unsigned char)*s))
        s++;

    if (s == name_start) {
        set_err(err, errlen, "line %d: missing function name after 'def'", lineno);
        return 0;
    }

    /* null-terminate name into a local buffer */
    int name_len = (int)(s - name_start);
    if (name_len >= DSP_FUNC_NAME_LEN) {
        set_err(err, errlen, "line %d: function name too long", lineno);
        return 0;
    }
    char name[DSP_FUNC_NAME_LEN];
    memcpy(name, name_start, name_len);
    name[name_len] = '\0';

    /* skip whitespace to body */
    while (s < line_end && isspace((unsigned char)*s))
        s++;

    if (s >= line_end) {
        set_err(err, errlen, "line %d: missing body for 'def %s'", lineno, name);
        return 0;
    }

    /* body is the rest of the line (trim trailing whitespace) */
    const char* body_start = s;
    const char* body_end = line_end;
    while (body_end > body_start && isspace((unsigned char)*(body_end - 1)))
        body_end--;

    int body_len = (int)(body_end - body_start);
    if (body_len >= DSP_FUNC_BODY_LEN) {
        set_err(err, errlen, "line %d: function body too long", lineno);
        return 0;
    }
    char body[DSP_FUNC_BODY_LEN];
    memcpy(body, body_start, body_len);
    body[body_len] = '\0';

    return dsp_func_define(ft, name, body, err, errlen) ? 1 : 0;
}

/* Next line of *p: [*start, *end) without its terminator; advances *p. */
static void next_line(const char** p, const char** start, const char** end)
{
    *start = *p;
    while (**p && **p != '\n' && **p != '\r')
        (*p)++;
    *end = *p;
    if (**p == '\r') (*p)++;
    if (**p == '\n') (*p)++;
}

int dsp_func_load_text(dsp_func_table* ft, const char* text,
                       char* err, int errlen)
{
    if (!ft || !text) return -1;

    int count = 0;
    int lineno = 0;
    const char* p = text;

    while (*p) {
        const char *line_start, *line_end;
        next_line(&p, &line_start, &line_end);
        lineno++;

        /* skip leading whitespace */
        const char* s = line_start;
        while (s < line_end && isspace((unsigned char)*s))
            s++;

        /* skip blank lines and comments */
        if (s >= line_end || *s == '#')
            continue;

        if (!load_def_line(ft, s, line_end, lineno, err, errlen))
            return -1;
        count++;
    }

    return count;
}

int dsp_func_table_text(const dsp_func_table* ft, char* out, int outlen)
{
    if (!out || outlen < 1) return -1;
    out[0] = '\0';
    if (!ft) return 0;
    int len = 0;
    for (int i = 0; i < ft->param_count + ft->count; i++) {
        int k = i < ft->param_count
            ? snprintf(out + len, outlen - len, "def param %s %.17g\n",
                       ft->params[i].name, ft->params[i].deflt)
            : snprintf(out + len, outlen - len, "def %s %s\n",
                       ft->funcs[i - ft->param_count].name,
                       ft->funcs[i - ft->param_count].body);
        if (k < 0 || k >= outlen - len) {
            out[0] = '\0';
            return -1;
        }
        len += k;
    }
    return len;
}

int dsp_code_split(dsp_func_table* ft, const char* text,
                   char* expr, int exprlen, char* err, int errlen)
{
    if (!ft || !text || !expr || exprlen < 1) return -1;
    expr[0] = '\0';

    /* defs go to a copy, so a bad line leaves ft as it was */
    dsp_func_table* tmp = (dsp_func_table*)DSP_ALLOC(sizeof(dsp_func_table));
    if (!tmp) {
        set_err(err, errlen, "out of memory");
        return -1;
    }
    *tmp = *ft;

    int count = 0, lineno = 0, len = 0;
    const char* p = text;
    while (*p) {
        const char *s, *line_end;
        next_line(&p, &s, &line_end);
        lineno++;

        const char* hash = memchr(s, '#', (size_t)(line_end - s));
        if (hash)
            line_end = hash;
        while (s < line_end && isspace((unsigned char)*s))
            s++;
        while (line_end > s && isspace((unsigned char)*(line_end - 1)))
            line_end--;
        if (s >= line_end)
            continue;

        if (line_end - s >= 3 && strncmp(s, "def", 3) == 0 &&
            (line_end - s == 3 || isspace((unsigned char)s[3]))) {
            if (!load_def_line(tmp, s, line_end, lineno, err, errlen)) {
                DSP_FREE(tmp);
                expr[0] = '\0';
                return -1;
            }
            count++;
            continue;
        }

        int n = (int)(line_end - s);
        if (len + (len ? 1 : 0) + n >= exprlen) {
            set_err(err, errlen, "line %d: expression too long", lineno);
            DSP_FREE(tmp);
            expr[0] = '\0';
            return -1;
        }
        if (len)
            expr[len++] = ' ';
        memcpy(expr + len, s, (size_t)n);
        len += n;
        expr[len] = '\0';
    }

    *ft = *tmp;
    DSP_FREE(tmp);
    return count;
}

/* ---- vocabulary ---- */

const char* dsp_builtin_name(int i, int* n_inputs)
{
    static const char* const extra[] = {
        "let", "param", "sr", "ms", "voice", "voices",
        "dup", "swap", "pop", "drop", "over", "rot", "nip", "tuck", "dup2",
        "in1", "in2", "in3", "in4", "in5", "in6", "in7", "in8",
        "fbread1", "fbread2", "fbread3", "fbread4",
        "fbwrite1", "fbwrite2", "fbwrite3", "fbwrite4",
    };
    /* table readers: stack inputs, then a name token */
    static const struct { const char* name; int n; } tables[] = {
        { "peek", 1 }, { "wave", 1 }, { "play", 2 },
    };
    const int n_tables = (int)(sizeof(tables) / sizeof(tables[0]));
    const int n_extra = (int)(sizeof(extra) / sizeof(extra[0]));
    if (n_inputs) *n_inputs = -1;
    if (i < 0) return NULL;
    for (size_t k = 0; k < DSP_OP_TABLE_LEN; k++) {
        if (i == 0) {
            if (n_inputs) *n_inputs = dsp_op_table[k].n_inputs;
            return dsp_op_table[k].name;
        }
        i--;
        if (dsp_op_table[k].alias) {
            if (i == 0) {
                if (n_inputs) *n_inputs = dsp_op_table[k].n_inputs;
                return dsp_op_table[k].alias;
            }
            i--;
        }
    }
    if (i < (int)DSP_STATEFUL_TABLE_LEN) {
        if (n_inputs) *n_inputs = dsp_stateful_table[i].n_inputs;
        return dsp_stateful_table[i].name;
    }
    i -= (int)DSP_STATEFUL_TABLE_LEN;
    if (i < n_tables) {
        if (n_inputs) *n_inputs = tables[i].n;
        return tables[i].name;
    }
    i -= n_tables;
    return i < n_extra ? extra[i] : NULL;
}

int dsp_format_number(char* buf, size_t n, double v)
{
    char tmp[40];
    if (!isfinite(v))
        return snprintf(buf, n, "%s", isnan(v) ? "nan" : v < 0 ? "-inf" : "inf");
    for (int digits = 15; digits <= 17; digits++) {
        snprintf(tmp, sizeof tmp, "%.*g", digits, v);
        if (strtod(tmp, NULL) == v)
            break;
    }
    if (!strpbrk(tmp, ".e"))
        strcat(tmp, ".0");
    return snprintf(buf, n, "%s", tmp);
}
