/*
 *  test_dsp_graph.c -- Unit tests for dsp_graph
 *
 *  Standalone test harness. Compile and run directly:
 *    cc -std=c11 -Wall -Wextra -o test_dsp_graph test_dsp_graph.c dsp_graph.c -lm
 *    ./test_dsp_graph
 */

#include "dsp_graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) \
    static void test_##name(void); \
    static void run_test_##name(void) { \
        tests_run++; \
        printf("  %-50s ", #name); \
        test_##name(); \
    } \
    static void test_##name(void)

#define ASSERT(cond) do { \
    if (!(cond)) { \
        printf("FAIL\n    %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        tests_failed++; \
        return; \
    } \
} while(0)

#define ASSERT_NEAR(a, b, eps) do { \
    double _a = (a), _b = (b), _e = (eps); \
    if (fabs(_a - _b) > _e) { \
        printf("FAIL\n    %s:%d: %g != %g (eps=%g)\n", __FILE__, __LINE__, _a, _b, _e); \
        tests_failed++; \
        return; \
    } \
} while(0)

#define PASS() do { printf("ok\n"); tests_passed++; } while(0)

#define SR 44100.0
#define VS 64

/* helper: compile, process one block, return graph (caller frees) */
static dsp_graph* compile_and_process(const char* expr, double** outs, long numouts)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile(expr, SR, VS, NULL, err, DSP_ERR_BUF);
    if (!g) {
        printf("FAIL\n    compile error: %s\n", err);
        return NULL;
    }
    dsp_graph_process(g, NULL, 0, outs, numouts, VS);
    return g;
}

/* ---- compilation tests ---- */

TEST(compile_const) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("42", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 1);
    ASSERT(g->node_count == 1);
    dsp_graph_free(g);
    PASS();
}

TEST(compile_empty_fails) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    PASS();
}

TEST(compile_unknown_token_fails) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("440 fizzbuzz", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "unknown token") != NULL);
    PASS();
}

TEST(compile_stack_underflow) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("+", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "underflow") != NULL);
    PASS();
}

/* ---- basic math processing ---- */

TEST(process_const) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("42", outs, 1);
    ASSERT(g != NULL);
    for (long i = 0; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_add) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("10 20 +", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_sub) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("50 20 -", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_mul) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("6 7 *", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_div) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("84 2 /", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_div_by_zero) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("42 0 /", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_neg_literal) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("-5", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], -5.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_pow) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("2 10 pow", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1024.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_mod) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("17 5 mod", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 2.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_min_max) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("3 7 min", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 3.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("3 7 max", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 7.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_clip) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("5 0 3 clip", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 3.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_mix) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("0 10 0.5 mix", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 5.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

/* ---- unary math ---- */

TEST(process_abs) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("-7 abs", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 7.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_neg) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("5 neg", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], -5.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_floor_ceil_round) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("3.7 floor", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 3.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("3.2 ceil", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 4.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("3.5 round", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 4.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_sign) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("-3 sign", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], -1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("5 sign", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("0 sign", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_comparisons) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    /* gt */
    dsp_graph* g = compile_and_process("5 3 gt", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("3 5 gt", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* lt */
    g = compile_and_process("3 5 lt", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("5 3 lt", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* gte */
    g = compile_and_process("5 5 gte", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("3 5 gte", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* lte */
    g = compile_and_process("5 5 lte", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("5 3 lte", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* eq */
    g = compile_and_process("7 7 eq", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("7 8 eq", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* neq */
    g = compile_and_process("7 8 neq", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("7 7 neq", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    PASS();
}

TEST(process_trig) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("0 sin", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("0 cos", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_wrap) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("2.7 wrap", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.7, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_mtof_ftom) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("69 mtof", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 440.0, 1e-6);
    dsp_graph_free(g);

    g = compile_and_process("440 ftom", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 69.0, 1e-6);
    dsp_graph_free(g);
    PASS();
}

TEST(process_db2a_a2db) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("0 db2a", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    g = compile_and_process("1 a2db", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

/* ---- stack manipulation ---- */

TEST(stack_dup) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("5 dup +", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 10.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(stack_swap) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("10 3 swap -", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], -7.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(stack_pop) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("42 99 pop", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(stack_over) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("3 4 over + +", outs, 1);
    ASSERT(g != NULL);
    /* over: 3 4 -> 3 4 3, then 3+4=7, 7+3=10 */
    ASSERT_NEAR(out_buf[0], 10.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(stack_rot) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* 1 2 3 rot -> 2 3 1, then 3-1=2, 2-2=0 */
    dsp_graph* g = compile_and_process("1 2 3 rot - swap pop", outs, 1);
    ASSERT(g != NULL);
    /* after rot: 2 3 1. sub: 2 (3-1=2). then swap pop leaves 2 */
    ASSERT_NEAR(out_buf[0], 2.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

/* ---- generators ---- */

TEST(process_sinosc) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("440 sinosc", outs, 1);
    ASSERT(g != NULL);
    /* first sample: sin(0) = 0 */
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    /* output should be bounded [-1,1] */
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] >= -1.0 && out_buf[i] <= 1.0);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(process_phasor) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("100 phasor", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    /* should be monotonically increasing for these few samples */
    for (long i = 1; i < VS; i++) {
        ASSERT(out_buf[i] > out_buf[i-1]);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(process_noise) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("noise", outs, 1);
    ASSERT(g != NULL);
    /* should be bounded [-1,1] and not all the same */
    int all_same = 1;
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] >= -1.0 && out_buf[i] <= 1.0);
        if (i > 0 && out_buf[i] != out_buf[0]) all_same = 0;
    }
    ASSERT(!all_same);
    dsp_graph_free(g);
    PASS();
}

TEST(process_noise_independent) {
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("noise noise", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    int all_same = 1;
    for (long i = 0; i < VS; i++) {
        if (out1[i] != out2[i]) { all_same = 0; break; }
    }
    ASSERT(!all_same);
    dsp_graph_free(g);
    PASS();
}

TEST(process_pink) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("pink", outs, 1);
    ASSERT(g != NULL);
    /* should produce varying output bounded roughly [-1,1] */
    int all_same = 1;
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] >= -2.0 && out_buf[i] <= 2.0);
        if (i > 0 && out_buf[i] != out_buf[0]) all_same = 0;
    }
    ASSERT(!all_same);
    dsp_graph_free(g);
    PASS();
}

TEST(process_pink_independent) {
    /* Two pink nodes in the same graph must have independent counters.
       Before the fix, a static counter was shared across all instances,
       causing identical output sequences when nodes were pulled in order. */
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("pink pink", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    /* The two pink nodes use different RNG seeds (same initial seed but
       pulled independently), so their outputs must differ. */
    int all_same = 1;
    for (long i = 0; i < VS; i++) {
        if (out1[i] != out2[i]) { all_same = 0; break; }
    }
    ASSERT(!all_same);
    dsp_graph_free(g);
    PASS();
}

TEST(process_dust) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* high density should produce some impulses */
    dsp_graph* g = compile_and_process("10000 dust", outs, 1);
    ASSERT(g != NULL);
    int has_impulse = 0;
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] == 0.0 || out_buf[i] == 1.0);
        if (out_buf[i] == 1.0) has_impulse = 1;
    }
    ASSERT(has_impulse);
    dsp_graph_free(g);
    PASS();
}

TEST(process_dust_independent) {
    /* Two dust nodes at high density should produce different impulse patterns */
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("10000 dust 10000 dust", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    int all_same = 1;
    for (long i = 0; i < VS; i++) {
        if (out1[i] != out2[i]) { all_same = 0; break; }
    }
    ASSERT(!all_same);
    dsp_graph_free(g);
    PASS();
}

TEST(process_tri) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("440 tri", outs, 1);
    ASSERT(g != NULL);
    /* first sample: 4*|0 - 0.5| - 1 = 4*0.5 - 1 = 1.0 */
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] >= -1.001 && out_buf[i] <= 1.001);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(process_saw) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("440 saw", outs, 1);
    ASSERT(g != NULL);
    /* first sample: 2*0 - 1 = -1.0 */
    ASSERT_NEAR(out_buf[0], -1.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_pulse) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("440 0.5 pulse", outs, 1);
    ASSERT(g != NULL);
    /* each sample should be +1 or -1 */
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] == 1.0 || out_buf[i] == -1.0);
    }
    dsp_graph_free(g);
    PASS();
}

/* ---- decay envelope ---- */

TEST(process_decay) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* trigger=1, time=0.01s -> decaying envelope */
    dsp_graph* g = compile_and_process("1 0.01 decay", outs, 1);
    ASSERT(g != NULL);
    /* first sample should be 1.0 (trigger fires) */
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    /* should be decreasing */
    for (long i = 1; i < VS; i++) {
        ASSERT(out_buf[i] < out_buf[i-1]);
        ASSERT(out_buf[i] >= 0.0);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(process_line) {
    /* trigger=1, time=0.01s -> ramp from 0 to 1 */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 0.01 line", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph_process(g, NULL, 0, outs, 1, VS);

    /* first sample should be 0.0 (ramp starts at 0, output before increment) */
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    /* should be monotonically increasing */
    for (long i = 1; i < VS; i++) {
        ASSERT(out_buf[i] >= out_buf[i - 1]);
        ASSERT(out_buf[i] >= 0.0 && out_buf[i] <= 1.0);
    }
    /* at 44100 Hz, 0.01s = 441 samples. After 64 samples we should be
       partway through (~14.5%), well above 0 */
    ASSERT(out_buf[VS - 1] > 0.1);
    ASSERT(out_buf[VS - 1] < 1.0);

    /* run enough blocks to complete the ramp, then verify it reaches 1.0 */
    for (int blk = 0; blk < 10; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out_buf[VS - 1], 1.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(process_ar) {
    /* trigger=1, attack=0.005s, release=0.005s */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 0.005 0.005 ar", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };

    /* run enough blocks to complete the full AR cycle (~441 samples total) */
    double peak = 0.0;
    int found_rise = 0, found_fall = 0;
    for (int blk = 0; blk < 10; blk++) {
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
        for (long i = 0; i < VS; i++) {
            ASSERT(out_buf[i] >= -1e-10 && out_buf[i] <= 1.0 + 1e-10);
            if (out_buf[i] > peak + 1e-10) found_rise = 1;
            if (out_buf[i] < peak - 1e-10) found_fall = 1;
            if (out_buf[i] > peak) peak = out_buf[i];
        }
    }
    /* envelope must have risen to ~1.0, then fallen back toward 0 */
    ASSERT_NEAR(peak, 1.0, 0.01);
    ASSERT(found_rise);
    ASSERT(found_fall);
    /* after full cycle, should be back at 0 */
    ASSERT_NEAR(out_buf[VS - 1], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

/* ---- filters ---- */

TEST(process_onepole) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* DC input through lowpass should converge to input value */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 1000 onepole", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    /* process many blocks to let filter settle */
    for (int block = 0; block < 100; block++) {
        for (int i = 0; i < g->node_count; i++)
            g->nodes[i].visited = 0;
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
    }
    ASSERT_NEAR(out_buf[VS-1], 1.0, 0.01);
    dsp_graph_free(g);
    PASS();
}

TEST(process_lag) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 0.001 lag", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    for (int block = 0; block < 100; block++) {
        for (int i = 0; i < g->node_count; i++)
            g->nodes[i].visited = 0;
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
    }
    ASSERT_NEAR(out_buf[VS-1], 1.0, 0.01);
    dsp_graph_free(g);
    PASS();
}

TEST(process_slew) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* slew with very fast rise/fall should track closely */
    dsp_graph* g = compile_and_process("1 0.0001 0.0001 slew", outs, 1);
    ASSERT(g != NULL);
    /* should approach 1.0 within the block */
    ASSERT(out_buf[VS-1] > 0.5);
    dsp_graph_free(g);
    PASS();
}

TEST(process_biquad) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* unity pass-through biquad: b0=1, b1=0, b2=0, a1=0, a2=0 */
    dsp_graph* g = compile_and_process("42 1 0 0 0 0 biquad", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_hp1) {
    /* DC input through a highpass should converge to 0 (DC is blocked) */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 1000 hp1", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };
    for (int blk = 0; blk < 100; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);

    /* after settling, DC should be fully rejected */
    ASSERT_NEAR(out_buf[VS - 1], 0.0, 1e-4);
    dsp_graph_free(g);
    PASS();
}

TEST(process_svflp_atten) {
    /* A lowpass at 100 Hz fed with a 10 kHz sine should heavily attenuate.
       We generate 10 kHz by using sinosc and check peak amplitude. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("10000 sinosc 100 0.707 svflp", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };
    /* let filter settle */
    for (int blk = 0; blk < 50; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);

    /* find peak amplitude -- should be heavily attenuated */
    double peak = 0.0;
    for (long i = 0; i < VS; i++) {
        double a = fabs(out_buf[i]);
        if (a > peak) peak = a;
    }
    /* 10 kHz is ~40 dB above 100 Hz cutoff; expect < 0.05 amplitude */
    ASSERT(peak < 0.05);
    dsp_graph_free(g);
    PASS();
}

TEST(process_svfhp_atten) {
    /* A highpass at 10 kHz fed with a 100 Hz sine should heavily attenuate. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("100 sinosc 10000 0.707 svfhp", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };
    for (int blk = 0; blk < 50; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);

    double peak = 0.0;
    for (long i = 0; i < VS; i++) {
        double a = fabs(out_buf[i]);
        if (a > peak) peak = a;
    }
    ASSERT(peak < 0.05);
    dsp_graph_free(g);
    PASS();
}

TEST(process_svfbp_atten) {
    /* A bandpass centered at 10 kHz fed with a 100 Hz sine should attenuate. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("100 sinosc 10000 0.707 svfbp", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double out_buf[VS];
    double* outs[] = { out_buf };
    for (int blk = 0; blk < 50; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);

    double peak = 0.0;
    for (long i = 0; i < VS; i++) {
        double a = fabs(out_buf[i]);
        if (a > peak) peak = a;
    }
    ASSERT(peak < 0.05);
    dsp_graph_free(g);
    PASS();
}

TEST(process_svfnotch) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    /* A notch filter at 1000 Hz should pass DC (0 Hz) through.
       Feed a constant (DC) signal; after settling, output ~= input. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 1000 0.707 svfnotch", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    /* run several blocks to let the filter settle */
    for (int blk = 0; blk < 100; blk++)
        dsp_graph_process(g, NULL, 0, outs, 1, VS);

    /* DC should pass through a notch (notch only rejects the center freq) */
    ASSERT_NEAR(out_buf[VS - 1], 1.0, 1e-4);
    dsp_graph_free(g);
    PASS();
}

/* ---- delay ---- */

TEST(process_delay) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* signal=1, delay=0 -> output=1 immediately */
    dsp_graph* g = compile_and_process("1 0 delay", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_delay_multi_sample) {
    /* Feed an impulse, delay by 10 samples.
       Sample 0..9 should be 0, sample 10 should be 1. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 10 delay", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    memset(in_buf, 0, sizeof(in_buf));
    in_buf[0] = 1.0;  /* impulse at sample 0 */

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    for (long i = 0; i < 10; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);
    ASSERT_NEAR(out_buf[10], 1.0, 1e-10);
    /* samples after impulse should be 0 again */
    for (long i = 11; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(process_delayf_integer) {
    /* At integer delay times, delayf should behave like delay */
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("1 0 delayf", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_delayf_fractional) {
    /* Feed an impulse (1 at sample 0, then 0), delay by 0.5 samples.
       At sample 0: write 1, read at pos -0.5 -> lerp(buf[0], buf[-1]) = lerp(1, 0) at frac=0.5 -> 0.5
       At sample 1: write 0, read at pos 0.5  -> lerp(buf[1], buf[0]) = lerp(0, 1) at frac=0.5 -> 0.5
       At sample 2: write 0, read at pos 1.5  -> lerp(buf[2], buf[1]) = lerp(0, 0) at frac=0.5 -> 0.0 */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 0.5 delayf", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    memset(in_buf, 0, sizeof(in_buf));
    in_buf[0] = 1.0;  /* impulse */

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    ASSERT_NEAR(out_buf[0], 0.5, 1e-10);
    ASSERT_NEAR(out_buf[1], 0.5, 1e-10);
    ASSERT_NEAR(out_buf[2], 0.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(delay_one_sample) {
    /* delay by 1 sample: impulse at sample 0 should appear at sample 1 */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 1 delay", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    memset(in_buf, 0, sizeof(in_buf));
    in_buf[0] = 1.0;

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    ASSERT_NEAR(out_buf[1], 1.0, 1e-10);
    for (long i = 2; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(delay_near_max) {
    /* delay value exceeding buf_len should be clamped to buf_len-1.
       buf_len = 4*SR = 176400. Request 200000 samples delay.
       Feed a constant 1.0 -- on first block, all reads are from zeroed buffer. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 200000 delay", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    for (long i = 0; i < VS; i++) in_buf[i] = 1.0;

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    /* all output should be 0 since we're reading from zeroed buffer at max delay */
    for (long i = 0; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(delayf_near_max) {
    /* delayf clamps to buf_len-2. Request a huge value.
       Feed constant 1.0 -- first block reads from zeroed buffer. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 200000.5 delayf", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    for (long i = 0; i < VS; i++) in_buf[i] = 1.0;

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    /* all output should be 0 since we're reading from zeroed buffer at clamped max */
    for (long i = 0; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(delayc_integer) {
    /* At integer delay times, delayc should pass through like delay/delayf */
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("1 0 delayc", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(delayc_fractional) {
    /* Feed an impulse (1 at sample 0, then 0), delay by 0.5 samples.
       Cubic Hermite uses 4 points: ym1, y0, y1, y2.
       The result should differ from linear interpolation's simple 0.5. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 0.5 delayc", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    memset(in_buf, 0, sizeof(in_buf));
    in_buf[0] = 1.0;  /* impulse */

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    /* Cubic Hermite with 4 points around each read position.
       Sample 0: ym1=0, y0=1, y1=0, y2=0; frac=0.5
         c0=1, c1=0, c2=-2.5, c3=1.5 -> 0.5625
       Sample 1: ym1=0, y0=0, y1=1, y2=0; frac=0.5
         c0=0, c1=0.5, c2=2, c3=-1.5 -> 0.5625
       Sample 2: ym1=0, y0=0, y1=0, y2=1; frac=0.5
         c0=0, c1=0, c2=-0.5, c3=0.5 -> -0.0625 */
    ASSERT_NEAR(out_buf[0], 0.5625, 1e-10);
    ASSERT_NEAR(out_buf[1], 0.5625, 1e-10);
    ASSERT_NEAR(out_buf[2], -0.0625, 1e-10);
    /* Verify cubic differs from linear (linear gives 0.5, 0.5, 0.0) */
    ASSERT(fabs(out_buf[0] - 0.5) > 0.01);

    dsp_graph_free(g);
    PASS();
}

TEST(delayc_near_max) {
    /* delayc clamps to buf_len-3. Request a huge value.
       Feed constant 1.0 -- first block reads from zeroed buffer. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 200000 delayc", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };
    for (long i = 0; i < VS; i++) in_buf[i] = 1.0;

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    /* all output should be 0 since we're reading from zeroed buffer at clamped max */
    for (long i = 0; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

/* ---- input routing ---- */

TEST(process_input) {
    double in_buf[VS];
    double out_buf[VS];
    for (long i = 0; i < VS; i++) in_buf[i] = 3.14;
    double* ins[] = { in_buf };
    double* outs[] = { out_buf };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 2 *", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    dsp_graph_process(g, ins, 1, outs, 1, VS);
    ASSERT_NEAR(out_buf[0], 6.28, 1e-10);
    dsp_graph_free(g);
    PASS();
}

/* ---- multi-output ---- */

TEST(multi_output_two) {
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("440 sinosc dup 0.3 *", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    /* output 1 = full sine, output 2 = 0.3x sine */
    for (long i = 0; i < VS; i++) {
        ASSERT_NEAR(out2[i], out1[i] * 0.3, 1e-10);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(multi_output_three) {
    double out1[VS], out2[VS], out3[VS];
    double* outs[] = { out1, out2, out3 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("1 2 3", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 3);
    dsp_graph_process(g, NULL, 0, outs, 3, VS);

    ASSERT_NEAR(out1[0], 1.0, 1e-10);
    ASSERT_NEAR(out2[0], 2.0, 1e-10);
    ASSERT_NEAR(out3[0], 3.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(multi_output_silence_extra) {
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };
    for (long i = 0; i < VS; i++) out2[i] = 99.0;

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("42", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 1);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    ASSERT_NEAR(out1[0], 42.0, 1e-10);
    /* outlet 2 should be silenced */
    ASSERT_NEAR(out2[0], 0.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(multi_output_too_many_fails) {
    char err[DSP_ERR_BUF];
    /* 9 values on stack exceeds DSP_MAX_OUTPUTS=8 */
    dsp_graph* g = dsp_compile("1 2 3 4 5 6 7 8 9", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "max") != NULL);
    PASS();
}

/* ---- feedback ---- */

TEST(feedback_basic) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    char err[DSP_ERR_BUF];
    /* fbread1 starts at 0, add 1, write back. After first block,
       fb bus should contain 1.0 */
    dsp_graph* g = dsp_compile("fbread1 1 + dup fbwrite1", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    /* first block: fbread=0, +1=1 for all samples */
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    ASSERT_NEAR(out_buf[VS-1], 1.0, 1e-10);

    /* second block: fbread=1 (from previous block's write), +1=2 */
    for (int i = 0; i < g->node_count; i++) g->nodes[i].visited = 0;
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out_buf[0], 2.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(feedback_compile_check) {
    char err[DSP_ERR_BUF];
    /* fbwrite is a sink -- should reduce stack by 1 */
    dsp_graph* g = dsp_compile("1 dup fbwrite1", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 1);
    ASSERT(g->fb_writer_count == 1);
    dsp_graph_free(g);
    PASS();
}

/* ---- let bindings ---- */

TEST(let_basic) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("21 let x  x x +", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(let_multi_output) {
    double out1[VS], out2[VS];
    double* outs[] = { out1, out2 };

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("440 sinosc let s  s  s 0.3 *", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs, 2, VS);

    for (long i = 0; i < VS; i++) {
        ASSERT_NEAR(out2[i], out1[i] * 0.3, 1e-10);
    }
    dsp_graph_free(g);
    PASS();
}

TEST(let_multiple_bindings) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("10 let a  20 let b  a b +", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(let_shadow) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("5 let x  10 let x  x", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 10.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(let_underflow_fails) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("let x", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "underflow") != NULL);
    PASS();
}

TEST(let_missing_name_fails) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("42 let", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "name") != NULL);
    PASS();
}

/* ---- multi-name let ---- */

TEST(let_multi_basic) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("10 20 let | a b | a b +", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(let_multi_three) {
    /* 440 110 200 let | d m c | -> d=200(top), m=110, c=440 */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("440 110 200 let | d m c | m sinosc d * c + sinosc",
                               SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    dsp_graph_free(g);
    PASS();
}

TEST(let_multi_single_bar) {
    double out_buf[VS];
    double* outs[] = { out_buf };

    dsp_graph* g = compile_and_process("42 let | x | x", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(let_multi_missing_bar) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("10 20 let | a b", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    PASS();
}

TEST(let_multi_underflow) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("10 let | a b |", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "underflow") != NULL);
    PASS();
}

TEST(let_multi_empty) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("let | |", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    PASS();
}

/* ---- constant folding ---- */

TEST(fold_basic_math) {
    char err[DSP_ERR_BUF];
    /* 21 21 + should fold to a single const node */
    dsp_graph* g = dsp_compile("21 21 +", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    /* all 3 nodes (two consts + add) should fold, leaving the add as const */
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_chain) {
    char err[DSP_ERR_BUF];
    /* 2 3 + 4 * = 20, should fold through the chain */
    dsp_graph* g = dsp_compile("2 3 + 4 *", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 20.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_mtof) {
    char err[DSP_ERR_BUF];
    /* 69 mtof should fold to 440 */
    dsp_graph* g = dsp_compile("69 mtof", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 440.0, 1e-6);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_no_fold_stateful) {
    char err[DSP_ERR_BUF];
    /* 440 sinosc -- sinosc is stateful, should NOT fold */
    dsp_graph* g = dsp_compile("440 sinosc", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_SINOSC);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_partial) {
    char err[DSP_ERR_BUF];
    /* 440 1.003 * sinosc -- the multiply should fold, sinosc should not */
    dsp_graph* g = dsp_compile("440 1.003 * sinosc", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_SINOSC);
    /* the sinosc's input should have been folded to const */
    ASSERT(g->root[0]->in[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->in[0]->state.constant, 441.32, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_let_reuse) {
    char err[DSP_ERR_BUF];
    /* 21 let x  x x + should fold to 42 */
    dsp_graph* g = dsp_compile("21 let x  x x +", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(fold_comparisons) {
    char err[DSP_ERR_BUF];

    /* 5 3 gt -> 1.0 */
    dsp_graph* g = dsp_compile("5 3 gt", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 1.0, 1e-10);
    dsp_graph_free(g);

    /* 3 5 gt -> 0.0 */
    g = dsp_compile("3 5 gt", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 0.0, 1e-10);
    dsp_graph_free(g);

    /* 3 3 eq -> 1.0 */
    g = dsp_compile("3 3 eq", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 1.0, 1e-10);
    dsp_graph_free(g);

    /* 3 4 neq -> 1.0 */
    g = dsp_compile("3 4 neq", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 1.0, 1e-10);
    dsp_graph_free(g);

    /* 5 5 lte -> 1.0 */
    g = dsp_compile("5 5 lte", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 1.0, 1e-10);
    dsp_graph_free(g);

    /* 3 5 gte -> 0.0 */
    g = dsp_compile("3 5 gte", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->type == DSP_CONST);
    ASSERT_NEAR(g->root[0]->state.constant, 0.0, 1e-10);
    dsp_graph_free(g);

    PASS();
}

/* ---- aliases ---- */

TEST(alias_add) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("10 20 add", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(alias_lerp) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("0 10 0.5 lerp", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 5.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(alias_drop) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("42 99 drop", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

/* ---- edge cases ---- */

TEST(process_sah) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    /* constant signal 42, constant trigger 1 -> should hold 42 */
    dsp_graph* g = compile_and_process("42 1 sah", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_sah_rising_edge) {
    /* sah should only capture on rising edge (trig goes from <=0 to >0).
       Feed changing signal with a trigger that fires at a specific sample. */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 in2 sah", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double sig_buf[VS], trig_buf[VS], out_buf[VS];
    double* ins[]  = { sig_buf, trig_buf };
    double* outs[] = { out_buf };

    /* signal ramps 0,1,2,...; trigger fires at sample 5 only */
    for (long i = 0; i < VS; i++) {
        sig_buf[i] = (double)i;
        trig_buf[i] = (i == 5) ? 1.0 : 0.0;
    }

    dsp_graph_process(g, ins, 2, outs, 1, VS);

    /* before trigger: held value is 0 (initial) */
    for (long i = 0; i < 5; i++)
        ASSERT_NEAR(out_buf[i], 0.0, 1e-10);
    /* at sample 5 and after: held value should be 5.0 */
    for (long i = 5; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 5.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(process_latch) {
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process("5 latch", outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 5.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(process_latch_zero_hold) {
    /* latch should hold the last non-zero value when input becomes 0 */
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("in1 latch", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);

    double in_buf[VS], out_buf[VS];
    double* ins[]  = { in_buf };
    double* outs[] = { out_buf };

    /* first 10 samples = 7.0, then zeros */
    for (long i = 0; i < VS; i++)
        in_buf[i] = (i < 10) ? 7.0 : 0.0;

    dsp_graph_process(g, ins, 1, outs, 1, VS);

    /* all samples should output 7.0: first 10 because input=7,
       rest because latch holds the last non-zero value */
    for (long i = 0; i < VS; i++)
        ASSERT_NEAR(out_buf[i], 7.0, 1e-10);

    dsp_graph_free(g);
    PASS();
}

TEST(graph_free_null) {
    /* should not crash */
    dsp_graph_free(NULL);
    PASS();
}

/* ---- compile-time functions ---- */

/* helper: compile with func table, process one block, return graph */
static dsp_graph* compile_with_funcs_and_process(const char* expr,
                                                  const dsp_func_table* funcs,
                                                  double** outs, long numouts)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile(expr, SR, VS, funcs, err, DSP_ERR_BUF);
    if (!g) {
        printf("FAIL\n    compile error: %s\n", err);
        return NULL;
    }
    dsp_graph_process(g, NULL, 0, outs, numouts, VS);
    return g;
}

TEST(func_basic) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "double", "dup +", NULL, 0);

    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process("21 double", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(func_nested) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "a", "2 *", NULL, 0);
    dsp_func_define(&ft, "b", "a 3 +", NULL, 0);

    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process("10 b", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 23.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(func_with_let) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "osc2", "let f f sinosc f 1.003 * sinosc + 0.5 *", NULL, 0);

    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process("440 osc2", &ft, outs, 1);
    ASSERT(g != NULL);
    /* output should be bounded */
    for (long i = 0; i < VS; i++) {
        ASSERT(out_buf[i] >= -1.1 && out_buf[i] <= 1.1);
    }
    ASSERT(g->num_roots == 1);
    dsp_graph_free(g);
    PASS();
}

TEST(func_undefined_fails) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("21 nope", SR, VS, &ft, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "unknown token") != NULL);
    PASS();
}

TEST(func_recursion_depth) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "r", "r", NULL, 0);

    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile("r", SR, VS, &ft, err, DSP_ERR_BUF);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "too deep") != NULL);
    PASS();
}

TEST(func_table_helpers) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    ASSERT(ft.count == 0);

    /* define */
    int ok = dsp_func_define(&ft, "foo", "1 +", NULL, 0);
    ASSERT(ok == 1);
    ASSERT(ft.count == 1);

    /* overwrite */
    ok = dsp_func_define(&ft, "foo", "2 +", NULL, 0);
    ASSERT(ok == 1);
    ASSERT(ft.count == 1);
    ASSERT(strcmp(ft.funcs[0].body, "2 +") == 0);

    /* define second */
    ok = dsp_func_define(&ft, "bar", "3 *", NULL, 0);
    ASSERT(ok == 1);
    ASSERT(ft.count == 2);

    /* undef */
    ok = dsp_func_undef(&ft, "foo");
    ASSERT(ok == 1);
    ASSERT(ft.count == 1);
    ASSERT(strcmp(ft.funcs[0].name, "bar") == 0);

    /* undef non-existent */
    ok = dsp_func_undef(&ft, "nope");
    ASSERT(ok == 0);

    /* clear */
    dsp_func_clear(&ft);
    ASSERT(ft.count == 0);

    PASS();
}

TEST(func_body_too_long) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];

    /* build a body string longer than DSP_FUNC_BODY_LEN (1024) */
    char long_body[2048];
    memset(long_body, 'x', sizeof(long_body));
    long_body[sizeof(long_body) - 1] = '\0';

    int ok = dsp_func_define(&ft, "big", long_body, err, DSP_ERR_BUF);
    ASSERT(ok == 0);
    ASSERT(strstr(err, "body too long") != NULL);
    ASSERT(ft.count == 0);
    PASS();
}

TEST(func_name_too_long) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];

    /* build a name string longer than DSP_FUNC_NAME_LEN (64) */
    char long_name[128];
    memset(long_name, 'a', sizeof(long_name));
    long_name[sizeof(long_name) - 1] = '\0';

    int ok = dsp_func_define(&ft, long_name, "1 +", err, DSP_ERR_BUF);
    ASSERT(ok == 0);
    ASSERT(strstr(err, "name too long") != NULL);
    ASSERT(ft.count == 0);
    PASS();
}

/* ---- file loading (dsp_func_load_text) ---- */

TEST(load_text_basic) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text =
        "def double dup +\n"
        "def triple dup dup + +\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == 2);
    ASSERT(ft.count == 2);

    /* verify both definitions work */
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process("21 double", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);

    g = compile_with_funcs_and_process("10 triple", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 30.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(load_text_comments) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text =
        "# this is a comment\n"
        "\n"
        "   # indented comment\n"
        "def double dup +\n"
        "\n"
        "   \n"
        "# another comment\n"
        "def negate neg\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == 2);
    ASSERT(ft.count == 2);
    PASS();
}

TEST(load_text_bad_line) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text =
        "def double dup +\n"
        "this is not a def\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == -1);
    ASSERT(strstr(err, "line 2") != NULL);
    ASSERT(strstr(err, "def") != NULL);
    PASS();
}

TEST(load_text_missing_body) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text = "def foo\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == -1);
    ASSERT(strstr(err, "missing body") != NULL);
    PASS();
}

TEST(load_text_integration) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text =
        "# prelude\n"
        "def double dup +\n"
        "def softclip tanh\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == 2);

    /* use loaded defs in a compiled expression */
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process("21 double", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);

    g = compile_with_funcs_and_process("0.5 softclip", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], tanh(0.5), 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(load_text_crlf) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* text = "def double dup +\r\ndef negate neg\r\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, text, err, DSP_ERR_BUF);
    ASSERT(n == 2);
    ASSERT(ft.count == 2);
    PASS();
}

TEST(load_text_prelude) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    const char* prelude =
        "# prelude.dsp -- common DSP function definitions\n"
        "#\n"
        "# Load via: [dsp_graph~ 1 2 prelude.dsp] or \"load prelude.dsp\"\n"
        "\n"
        "# ------- math utilities -------\n"
        "def double dup +\n"
        "def half 0.5 *\n"
        "def square dup *\n"
        "def reciprocal 1 swap /\n"
        "def clamp01 0 1 clip\n"
        "def bipolar 2 * 1 -\n"
        "def unipolar 1 + 0.5 *\n"
        "\n"
        "# ------- conversions -------\n"
        "def semi2ratio 12 / 2 swap pow\n"
        "def bpm2hz 60 /\n"
        "\n"
        "# ------- waveshaping -------\n"
        "def softclip tanh\n"
        "def hardclip -1 1 clip\n"
        "def saturate dup abs 1 + /\n"
        "\n"
        "# ------- oscillators -------\n"
        "def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *\n"
        "def subosc let | f | f sinosc f 0.5 * sinosc + 0.5 *\n"
        "def fmosc let | d m c | m sinosc d * c + sinosc\n"
        "def ring sinosc *\n"
        "\n"
        "# ------- filters -------\n"
        "def lp 0.707 svflp\n"
        "def hp 0.707 svfhp\n"
        "def dcblock 20 hp1\n"
        "\n"
        "# ------- conditionals -------\n"
        "def select mix\n"
        "def gate let | t s | s s t gt *\n"
        "\n"
        "# ------- dynamics -------\n"
        "def noiseburst decay noise *\n"
        "def burst let | t | t 0.002 0.05 ar noise *\n"
        "\n"
        "# ------- effects -------\n"
        "def flange let | r s | s s r sinosc 20 * 40 + delayf + 0.5 *\n"
        "\n"
        "# ------- stereo -------\n"
        "def pan let | p s | s 1 p - * s p *\n"
        "def spread let | f | f 1.003 * sinosc f 0.997 * sinosc\n";

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, prelude, err, DSP_ERR_BUF);
    ASSERT(n == 26);
    ASSERT(ft.count == 26);

    double out_buf[VS];
    double* outs[] = { out_buf };

    /* double */
    dsp_graph* g = compile_with_funcs_and_process("21 double", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);

    /* half */
    g = compile_with_funcs_and_process("10 half", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 5.0, 1e-10);
    dsp_graph_free(g);

    /* square */
    g = compile_with_funcs_and_process("7 square", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 49.0, 1e-10);
    dsp_graph_free(g);

    /* reciprocal */
    g = compile_with_funcs_and_process("4 reciprocal", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.25, 1e-10);
    dsp_graph_free(g);

    /* clamp01 */
    g = compile_with_funcs_and_process("1.5 clamp01", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    /* bipolar: 0.5 -> 0.0 */
    g = compile_with_funcs_and_process("0.5 bipolar", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* unipolar: 0.0 -> 0.5 */
    g = compile_with_funcs_and_process("0 unipolar", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.5, 1e-10);
    dsp_graph_free(g);

    /* semi2ratio: 12 semitones = octave = 2.0 */
    g = compile_with_funcs_and_process("12 semi2ratio", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 2.0, 1e-6);
    dsp_graph_free(g);

    /* bpm2hz: 120 BPM = 2 Hz */
    g = compile_with_funcs_and_process("120 bpm2hz", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 2.0, 1e-10);
    dsp_graph_free(g);

    /* hardclip */
    g = compile_with_funcs_and_process("5 hardclip", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 1.0, 1e-10);
    dsp_graph_free(g);

    /* saturate: 0.5/(1+0.5) = 1/3 */
    g = compile_with_funcs_and_process("0.5 saturate", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.5 / 1.5, 1e-10);
    dsp_graph_free(g);

    /* softclip: tanh(1) */
    g = compile_with_funcs_and_process("1 softclip", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], tanh(1.0), 1e-10);
    dsp_graph_free(g);

    /* osc2 compiles and produces bounded output */
    g = compile_with_funcs_and_process("440 osc2", &ft, outs, 1);
    ASSERT(g != NULL);
    for (long i = 0; i < VS; i++)
        ASSERT(out_buf[i] >= -1.1 && out_buf[i] <= 1.1);
    dsp_graph_free(g);

    /* subosc compiles and produces bounded output */
    g = compile_with_funcs_and_process("440 subosc", &ft, outs, 1);
    ASSERT(g != NULL);
    for (long i = 0; i < VS; i++)
        ASSERT(out_buf[i] >= -1.1 && out_buf[i] <= 1.1);
    dsp_graph_free(g);

    /* fmosc compiles */
    g = compile_with_funcs_and_process("440 110 200 fmosc", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* lp compiles (needs signal + freq) */
    g = compile_with_funcs_and_process("noise 2000 lp", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* hp compiles */
    g = compile_with_funcs_and_process("noise 200 hp", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* dcblock compiles */
    g = compile_with_funcs_and_process("noise dcblock", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* ring compiles */
    g = compile_with_funcs_and_process("440 sinosc 110 ring", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* select: 10 20 1 select -> 20 (cond=1 picks second) */
    g = compile_with_funcs_and_process("10 20 1 select", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 20.0, 1e-10);
    dsp_graph_free(g);

    /* select: 10 20 0 select -> 10 (cond=0 picks first) */
    g = compile_with_funcs_and_process("10 20 0 select", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 10.0, 1e-10);
    dsp_graph_free(g);

    /* gate: 0.8 0.5 gate -> 0.8 (above threshold) */
    g = compile_with_funcs_and_process("0.8 0.5 gate", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.8, 1e-10);
    dsp_graph_free(g);

    /* gate: 0.3 0.5 gate -> 0 (below threshold) */
    g = compile_with_funcs_and_process("0.3 0.5 gate", &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.0, 1e-10);
    dsp_graph_free(g);

    /* burst compiles (trigger + ar + noise) */
    g = compile_with_funcs_and_process("1 burst", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* flange compiles (signal + lfo rate + delayf) */
    g = compile_with_funcs_and_process("440 sinosc 0.5 flange", &ft, outs, 1);
    ASSERT(g != NULL);
    dsp_graph_free(g);

    /* pan produces 2 outputs */
    double out2[VS];
    double* outs_stereo[] = { out_buf, out2 };
    char perr[DSP_ERR_BUF];
    g = dsp_compile("440 sinosc 0.3 * 0.25 pan", SR, VS, &ft, perr, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs_stereo, 2, VS);
    /* pos=0.25: L = signal*0.75, R = signal*0.25 -> L > R */
    ASSERT(fabs(out_buf[1]) > fabs(out2[1]));
    dsp_graph_free(g);

    /* spread produces 2 outputs */
    g = dsp_compile("440 spread", SR, VS, &ft, perr, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 2);
    dsp_graph_process(g, NULL, 0, outs_stereo, 2, VS);
    dsp_graph_free(g);

    PASS();
}

TEST(load_text_empty) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);

    char err[DSP_ERR_BUF];
    int n = dsp_func_load_text(&ft, "", err, DSP_ERR_BUF);
    ASSERT(n == 0);
    ASSERT(ft.count == 0);

    n = dsp_func_load_text(&ft, "# only comments\n\n", err, DSP_ERR_BUF);
    ASSERT(n == 0);
    PASS();
}

/* ---- main ---- */

/* ==== review follow-up: helpers ==== */

static dsp_graph* try_compile(const char* expr, const dsp_func_table* ft, char* err)
{
    return dsp_compile(expr, SR, VS, ft, err, DSP_ERR_BUF);
}

/* process nblocks with optional single input buffer; output of last block in out */
static void run_blocks(dsp_graph* g, double* in, double* out, int nblocks)
{
    double* ins[] = { in };
    double* outs[] = { out };
    for (int b = 0; b < nblocks; b++)
        dsp_graph_process(g, in ? ins : NULL, in ? 1 : 0, outs, 1, VS);
}

/* peak |x| over nblocks after skipping `skip` blocks */
static double peak_after(dsp_graph* g, int skip, int nblocks)
{
    double out[VS];
    run_blocks(g, NULL, out, skip);
    double pk = 0.0;
    for (int b = 0; b < nblocks; b++) {
        run_blocks(g, NULL, out, 1);
        for (int i = 0; i < VS; i++)
            if (fabs(out[i]) > pk) pk = fabs(out[i]);
    }
    return pk;
}

/* ratio var(x[n]-x[n-1]) / var(x): 2 for white noise, smaller for redder noise */
static double diff_ratio(const char* expr)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile(expr, SR, VS, NULL, err, DSP_ERR_BUF);
    if (!g) return -1.0;
    double out[VS], prev = 0.0, sx = 0.0, sxx = 0.0, sdd = 0.0;
    long cnt = 0;
    for (int b = 0; b < 400; b++) {
        run_blocks(g, NULL, out, 1);
        for (int i = 0; i < VS; i++) {
            if (b > 20) {
                sx += out[i]; sxx += out[i] * out[i];
                sdd += (out[i] - prev) * (out[i] - prev);
                cnt++;
            }
            prev = out[i];
        }
    }
    dsp_graph_free(g);
    double mean = sx / cnt;
    double var = sxx / cnt - mean * mean;
    return (sdd / cnt) / var;
}

/* ==== B1: graph slot ==== */

TEST(slot_basic) {
    dsp_graph_slot slot;
    dsp_slot_init(&slot);
    double out[VS];
    double* outs[] = { out };
    ASSERT(dsp_slot_process(&slot, NULL, 0, outs, 1, VS) == 0);
    char err[DSP_ERR_BUF];
    dsp_slot_replace(&slot, try_compile("7", NULL, err));
    ASSERT(dsp_slot_get(&slot) != NULL);
    ASSERT(dsp_slot_process(&slot, NULL, 0, outs, 1, VS) == 1);
    ASSERT_NEAR(out[0], 7.0, 1e-12);
    dsp_slot_replace(&slot, NULL);
    ASSERT(dsp_slot_get(&slot) == NULL);
    PASS();
}

#ifndef _WIN32
#include <pthread.h>
#include <unistd.h>

typedef struct {
    dsp_graph_slot* slot;
    atomic_int      stop;
    atomic_int      released;
    long            blocks;
} slot_ctx;

/* simulates an audio thread that holds the slot for 50 ms */
static void* slow_audio(void* arg)
{
    slot_ctx* c = (slot_ctx*)arg;
    atomic_fetch_add(&c->slot->epoch, 1u);   /* enter block */
    usleep(50000);
    atomic_store(&c->released, 1);
    atomic_fetch_add(&c->slot->epoch, 1u);   /* leave block */
    return NULL;
}

TEST(slot_replace_waits_for_audio) {
    dsp_graph_slot slot;
    dsp_slot_init(&slot);
    char err[DSP_ERR_BUF];
    dsp_slot_replace(&slot, try_compile("1", NULL, err));
    slot_ctx c = { &slot, 0, 0, 0 };
    pthread_t th;
    pthread_create(&th, NULL, slow_audio, &c);
    usleep(5000);   /* let the thread enter its block */
    dsp_slot_replace(&slot, try_compile("2", NULL, err));
    int released = atomic_load(&c.released);
    pthread_join(th, NULL);
    dsp_slot_replace(&slot, NULL);
    ASSERT(released == 1);
    PASS();
}

static void* audio_loop(void* arg)
{
    slot_ctx* c = (slot_ctx*)arg;
    double out[VS];
    double* outs[] = { out };
    while (!atomic_load(&c->stop)) {
        dsp_slot_process(c->slot, NULL, 0, outs, 1, VS);
        c->blocks++;
    }
    return NULL;
}

TEST(slot_stress_swap) {
    dsp_graph_slot slot;
    dsp_slot_init(&slot);
    slot_ctx c = { &slot, 0, 0, 0 };
    pthread_t th;
    pthread_create(&th, NULL, audio_loop, &c);
    char err[DSP_ERR_BUF];
    int ok = 1;
    for (int i = 0; i < 2000; i++) {
        dsp_graph* g = try_compile("440 sinosc 1 ms delay 2000 0.7 svflp 0.3 *", NULL, err);
        if (!g) { ok = 0; break; }
        dsp_slot_replace(&slot, g);
    }
    atomic_store(&c.stop, 1);
    pthread_join(th, NULL);
    dsp_slot_replace(&slot, NULL);
    ASSERT(ok);
    ASSERT(c.blocks > 0);
    PASS();
}
#endif

/* ==== B2 / B3: compiler fixes ==== */

TEST(fbwrite_duplicate_bus_fails) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("1 fbwrite1 2 fbwrite1 0", NULL, err);
    ASSERT(g == NULL);
    ASSERT(strstr(err, "fbwrite1") != NULL);
    PASS();
}

TEST(let_shadows_builtin) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("5 let sin sin", NULL, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 5.0, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(let_reserved_name_fails) {
    char err[DSP_ERR_BUF];
    ASSERT(try_compile("5 let dup dup", NULL, err) == NULL);
    ASSERT(strstr(err, "reserved") != NULL);
    ASSERT(try_compile("5 let | in1 | 0", NULL, err) == NULL);
    ASSERT(strstr(err, "reserved") != NULL);
    PASS();
}

TEST(def_shadows_builtin) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    ASSERT(dsp_func_define(&ft, "saw", "sawbl", NULL, 0));
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("440 saw", &ft, err);
    ASSERT(g != NULL);
    int found = 0;
    for (int i = 0; i < g->node_count; i++)
        if (g->nodes[i].type == DSP_SAWBL) found = 1;
    ASSERT(found);
    dsp_graph_free(g);
    PASS();
}

TEST(def_reserved_name_fails) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    ASSERT(dsp_func_define(&ft, "dup", "1", err, DSP_ERR_BUF) == 0);
    ASSERT(strstr(err, "reserved") != NULL);
    PASS();
}

TEST(def_let_scoped) {
    /* the def's internal 'x' must not replace the caller's 'x' */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "twice", "let x x x +", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("100 let x 3 twice pop x", &ft, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 100.0, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(def_let_lexical) {
    /* a def body does not see its caller's let or param names */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "inner", "x", NULL, 0);
    dsp_func_define(&ft, "outer", "5 let x inner", NULL, 0);
    char err[DSP_ERR_BUF];
    ASSERT(try_compile("outer", &ft, err) == NULL);
    ASSERT(strstr(err, "unknown token 'x'") != NULL);
    ASSERT(try_compile("5 let x inner", &ft, err) == NULL);
    ASSERT(strstr(err, "unknown token 'x'") != NULL);
    ASSERT(try_compile("5 param x inner", &ft, err) == NULL);
    ASSERT(strstr(err, "unknown token 'x'") != NULL);
    PASS();
}

TEST(def_trailing_keyword_fails) {
    /* a let or param at the end of a body must not take a caller token as its name */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "f", "5 let", NULL, 0);
    dsp_func_define(&ft, "g", "5 let |", NULL, 0);
    dsp_func_define(&ft, "h", "5 6 let | a", NULL, 0);
    dsp_func_define(&ft, "p", "5 param", NULL, 0);
    char err[DSP_ERR_BUF];
    const char* cases[] = { "f x x", "g x |", "h b |", "p x" };
    for (int i = 0; i < 4; i++) {
        ASSERT(try_compile(cases[i], &ft, err) == NULL);
        ASSERT(strstr(err, "at end of def body") != NULL);
    }
    PASS();
}

TEST(def_complete_let_still_works) {
    /* a let whose names all sit in the body still compiles */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "f", "5 6 let | a b | a b +", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("f", &ft, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 11.0, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(def_let_caller_restored) {
    /* after a call returns, the caller's bindings are visible again */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "three", "3", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("100 let x three x +", &ft, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 103.0, 1e-12);
    dsp_graph_free(g);
    PASS();
}

/* ==== A2: params ==== */

TEST(param_default_and_binding) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("0.25 param amp amp +", NULL, err);
    ASSERT(g != NULL);
    ASSERT(g->param_count == 1);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 0.5, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(param_set_smooths_to_target) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("0 param amp", NULL, err);
    ASSERT(g != NULL);
    ASSERT(dsp_graph_set_param(g, "amp", 1.0) == 1);
    ASSERT(dsp_graph_set_param(g, "nope", 1.0) == 0);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    /* smoothed: rises monotonically, does not jump */
    ASSERT(out[0] > 0.0 && out[0] < 0.01);
    for (int i = 1; i < VS; i++)
        ASSERT(out[i] > out[i - 1]);
    /* 10 ms time constant: well settled after 200 ms */
    run_blocks(g, NULL, out, (int)(0.2 * SR / VS));
    ASSERT_NEAR(out[VS - 1], 1.0, 1e-6);
    dsp_graph_free(g);
    PASS();
}

TEST(param_reuse_and_conflict) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("3 param k 3 param k +", NULL, err);
    ASSERT(g != NULL);
    ASSERT(g->param_count == 1);
    dsp_graph_free(g);
    ASSERT(try_compile("3 param k 4 param k +", NULL, err) == NULL);
    ASSERT(strstr(err, "different default") != NULL);
    ASSERT(try_compile("in1 param k", NULL, err) == NULL);
    ASSERT(strstr(err, "must be a number") != NULL);
    ASSERT(try_compile("3 param sr", NULL, err) == NULL);
    PASS();
}

TEST(param_inherit) {
    char err[DSP_ERR_BUF];
    dsp_graph* a = try_compile("440 param f 1 param g +", NULL, err);
    ASSERT(a != NULL);
    dsp_graph_set_param(a, "f", 220.0);
    dsp_graph_set_param(a, "g", 9.0);
    /* f keeps its default text -> inherits 220; g's default changed -> 2 */
    dsp_graph* b = try_compile("440 param f 2 param g +", NULL, err);
    ASSERT(b != NULL);
    dsp_graph_inherit_params(b, a);
    double out[VS];
    run_blocks(b, NULL, out, 1);
    ASSERT_NEAR(out[0], 222.0, 1e-9);
    dsp_graph_free(a);
    dsp_graph_free(b);
    PASS();
}

/* ==== header params (def param) ==== */

/* compile expr against ft, run one block, return out[0] */
static double eval_first(const char* expr, const dsp_func_table* ft, int* ok)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile(expr, ft, err);
    *ok = g != NULL;
    if (!g) return 0.0;
    double out[VS];
    run_blocks(g, NULL, out, 1);
    dsp_graph_free(g);
    return out[0];
}

TEST(header_param_visible_in_def) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    ASSERT(dsp_func_define(&ft, "param", "freq 440", NULL, 0));
    ASSERT(dsp_func_define(&ft, "twice", "freq 2 *", NULL, 0));
    int ok;
    ASSERT_NEAR(eval_first("freq", &ft, &ok), 440.0, 1e-12);
    ASSERT(ok);
    /* no declaration in the expression: order cannot matter */
    ASSERT_NEAR(eval_first("twice", &ft, &ok), 880.0, 1e-12);
    ASSERT(ok);
    PASS();
}

TEST(header_param_one_object) {
    /* top level, def body and inline param all reach one param */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    dsp_func_define(&ft, "f", "freq", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("freq f + 440 param freq +", &ft, err);
    ASSERT(g != NULL);
    ASSERT(g->param_count == 1);
    ASSERT(dsp_graph_set_param(g, "freq", 100.0) == 1);
    double out[VS];
    run_blocks(g, NULL, out, (int)(0.5 * SR / VS));
    ASSERT_NEAR(out[VS - 1], 300.0, 1e-6);
    dsp_graph_free(g);
    /* an inline default that disagrees is an error, as for inline params */
    ASSERT(try_compile("500 param freq", &ft, err) == NULL);
    ASSERT(strstr(err, "different default") != NULL);
    PASS();
}

TEST(header_param_listed_unused) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "amp 0.3", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("1", &ft, err);
    ASSERT(g != NULL);
    ASSERT(g->param_count == 1);
    ASSERT(strcmp(g->params[0].name, "amp") == 0);
    ASSERT(dsp_graph_set_param(g, "amp", 0.5) == 1);
    dsp_graph_free(g);
    PASS();
}

TEST(header_param_lookup_order) {
    /* a local let shadows a header param; a param never shadows a builtin */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    int ok;
    ASSERT_NEAR(eval_first("5 let freq freq", &ft, &ok), 5.0, 1e-12);
    ASSERT(ok);
    char err[DSP_ERR_BUF];
    ASSERT(dsp_func_define(&ft, "param", "mix 0.5", err, DSP_ERR_BUF) == 0);
    ASSERT(strstr(err, "builtin") != NULL);
    ASSERT(dsp_func_define(&ft, "param", "lerp 0.5", err, DSP_ERR_BUF) == 0);
    ASSERT(dsp_func_define(&ft, "param", "sinosc 1", err, DSP_ERR_BUF) == 0);
    PASS();
}

TEST(header_param_body_validation) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    const char* bad[] = { "freq", "freq sinosc", "freq 440 3", "440", "440 freq", "" };
    for (int i = 0; i < 6; i++) {
        ASSERT(dsp_func_define(&ft, "param", bad[i], err, DSP_ERR_BUF) == 0);
        ASSERT(strstr(err, "expected '<name> <number>'") != NULL);
    }
    ASSERT(dsp_func_define(&ft, "param", "dup 1", err, DSP_ERR_BUF) == 0);
    ASSERT(strstr(err, "reserved") != NULL);
    ASSERT(dsp_func_define(&ft, "param", "lo -1.5", err, DSP_ERR_BUF) == 1);
    ASSERT(ft.param_count == 1 && ft.params[0].deflt == -1.5);
    PASS();
}

TEST(param_reset_to_defaults) {
    /* header and inline params return to their defaults, smoothed */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* a = try_compile("freq 2 param amp +", &ft, err);
    ASSERT(a != NULL);
    double out[VS];
    dsp_graph_set_param(a, "freq", 100.0);
    dsp_graph_set_param(a, "amp", 5.0);
    run_blocks(a, NULL, out, (int)(0.5 * SR / VS));
    ASSERT_NEAR(out[VS - 1], 105.0, 1e-6);
    ASSERT(dsp_graph_reset_params(a) == 2);
    run_blocks(a, NULL, out, 1);
    ASSERT(out[0] > 105.0 && out[0] < 442.0);   /* moving, not jumped */
    run_blocks(a, NULL, out, (int)(0.5 * SR / VS));
    ASSERT_NEAR(out[VS - 1], 442.0, 1e-6);
    /* the set mark is gone: a new header default now applies */
    dsp_func_define(&ft, "param", "freq 220", NULL, 0);
    dsp_graph* b = try_compile("freq", &ft, err);
    ASSERT(b != NULL);
    dsp_graph_inherit_params(b, a);
    run_blocks(b, NULL, out, 1);
    ASSERT_NEAR(out[0], 220.0, 1e-9);
    ASSERT(dsp_graph_reset_params(NULL) == 0);
    dsp_graph_free(a);
    dsp_graph_free(b);
    PASS();
}

TEST(param_reset_one) {
    /* only the named param returns to its default */
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("440 param freq 2 param amp +", NULL, err);
    ASSERT(g != NULL);
    dsp_graph_set_param(g, "freq", 100.0);
    dsp_graph_set_param(g, "amp", 5.0);
    double d = 0.0;
    ASSERT(dsp_graph_reset_param(g, "freq", &d) == 1);
    ASSERT(d == 440.0);
    ASSERT(g->params[0].user_set == 0 && g->params[1].user_set == 1);
    double out[VS];
    run_blocks(g, NULL, out, (int)(0.5 * SR / VS));
    ASSERT_NEAR(out[VS - 1], 445.0, 1e-6);
    ASSERT(dsp_graph_reset_param(g, "nope", &d) == 0);
    ASSERT(dsp_graph_reset_param(g, "amp", NULL) == 1);
    ASSERT(dsp_graph_reset_param(NULL, "amp", NULL) == 0);
    dsp_graph_free(g);
    PASS();
}

TEST(header_param_number_text) {
    /* number spellings Max's atom-to-text conversion may produce */
    const char* bodies[] = { "freq 440", "freq 440.", "freq 440.000000", "freq  440.0 ", "freq 4.4e2" };
    for (int i = 0; i < 5; i++) {
        dsp_func_table ft;
        dsp_func_table_init(&ft);
        ASSERT(dsp_func_define(&ft, "param", bodies[i], NULL, 0) == 1);
        ASSERT(ft.params[0].deflt == 440.0);
    }
    PASS();
}

TEST(header_param_def_name_clash) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    dsp_func_define(&ft, "tone", "sinosc", NULL, 0);
    ASSERT(dsp_func_define(&ft, "param", "tone 1", err, DSP_ERR_BUF) == 0);
    ASSERT(strstr(err, "already a def") != NULL);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    ASSERT(dsp_func_define(&ft, "freq", "440", err, DSP_ERR_BUF) == 0);
    ASSERT(strstr(err, "already a param") != NULL);
    PASS();
}

TEST(header_param_redeclare) {
    /* a new default replaces the old; a runtime-set value survives it */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    dsp_func_define(&ft, "param", "cut 2000", NULL, 0);
    char err[DSP_ERR_BUF];
    dsp_graph* a = try_compile("freq cut +", &ft, err);
    ASSERT(a != NULL);
    dsp_graph_set_param(a, "freq", 300.0);
    ASSERT(dsp_func_define(&ft, "param", "freq 220", NULL, 0));
    ASSERT(dsp_func_define(&ft, "param", "cut 1000", NULL, 0));
    ASSERT(ft.param_count == 2);
    dsp_graph* b = try_compile("freq cut +", &ft, err);
    ASSERT(b != NULL);
    ASSERT(b->params[0].deflt == 220.0);
    dsp_graph_inherit_params(b, a);
    /* freq was set -> 300; cut was not -> new default 1000 */
    double out[VS];
    run_blocks(b, NULL, out, 1);
    ASSERT_NEAR(out[0], 1300.0, 1e-9);
    /* the set state carries forward through a further recompile */
    ASSERT(dsp_func_define(&ft, "param", "freq 110", NULL, 0));
    dsp_graph* c = try_compile("freq", &ft, err);
    ASSERT(c != NULL);
    dsp_graph_inherit_params(c, b);
    run_blocks(c, NULL, out, 1);
    ASSERT_NEAR(out[0], 300.0, 1e-9);
    dsp_graph_free(a);
    dsp_graph_free(b);
    dsp_graph_free(c);
    PASS();
}

TEST(header_param_undef_clear) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    dsp_func_define(&ft, "param", "freq 440", NULL, 0);
    dsp_func_define(&ft, "param", "amp 0.3", NULL, 0);
    dsp_func_define(&ft, "tone", "freq sinosc", NULL, 0);
    char err[DSP_ERR_BUF];
    ASSERT(dsp_func_undef(&ft, "freq") == 1);
    ASSERT(ft.param_count == 1 && strcmp(ft.params[0].name, "amp") == 0);
    ASSERT(try_compile("tone", &ft, err) == NULL);
    ASSERT(strstr(err, "unknown token 'freq'") != NULL);
    dsp_func_clear(&ft);
    ASSERT(ft.param_count == 0 && ft.count == 0);
    PASS();
}

TEST(header_param_load_text) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    const char* text =
        "# voice\n"
        "def param freq 440\n"
        "def param cut 2000\n"
        "def param amp 0.3\n"
        "def voice freq sawbl cut 0.7 ladder amp *\n";
    ASSERT(dsp_func_load_text(&ft, text, err, DSP_ERR_BUF) == 4);
    ASSERT(ft.param_count == 3 && ft.count == 1);
    dsp_graph* g = try_compile("voice", &ft, err);
    ASSERT(g != NULL);
    ASSERT(g->param_count == 3);
    dsp_graph_free(g);
    ASSERT(dsp_func_load_text(&ft, "def param freq\n", err, DSP_ERR_BUF) == -1);
    PASS();
}

/* ==== A4: units ==== */

TEST(units_sr_ms) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("sr 10 ms", NULL, err);
    ASSERT(g != NULL);
    double o1[VS], o2[VS];
    double* outs[] = { o1, o2 };
    dsp_graph_process(g, NULL, 0, outs, 2, VS);
    ASSERT_NEAR(o1[0], SR, 1e-9);
    ASSERT_NEAR(o2[0], 441.0, 1e-9);
    ASSERT(g->root[1]->type == DSP_CONST);   /* folded */
    dsp_graph_free(g);
    PASS();
}

/* ==== stack words and math ==== */

TEST(stack_nip_tuck_dup2) {
    char err[DSP_ERR_BUF];
    double o[4][VS];
    double* outs[] = { o[0], o[1], o[2], o[3] };
    dsp_graph* g = try_compile("1 2 nip", NULL, err);
    ASSERT(g && g->num_roots == 1);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(o[0][0], 2.0, 0);
    dsp_graph_free(g);
    g = try_compile("1 2 tuck", NULL, err);
    ASSERT(g && g->num_roots == 3);
    dsp_graph_process(g, NULL, 0, outs, 3, VS);
    ASSERT_NEAR(o[0][0], 2.0, 0); ASSERT_NEAR(o[1][0], 1.0, 0); ASSERT_NEAR(o[2][0], 2.0, 0);
    dsp_graph_free(g);
    g = try_compile("1 2 dup2", NULL, err);
    ASSERT(g && g->num_roots == 4);
    dsp_graph_process(g, NULL, 0, outs, 4, VS);
    ASSERT_NEAR(o[0][0], 1.0, 0); ASSERT_NEAR(o[1][0], 2.0, 0);
    ASSERT_NEAR(o[2][0], 1.0, 0); ASSERT_NEAR(o[3][0], 2.0, 0);
    dsp_graph_free(g);
    PASS();
}

TEST(math_tan_atan_atan2_hypot) {
    char err[DSP_ERR_BUF];
    double o[4][VS];
    double* outs[] = { o[0], o[1], o[2], o[3] };
    /* in1 keeps the nodes unfolded */
    dsp_graph* g = try_compile("in1 0.5 + tan in1 1 + atan in1 1 + in1 1 - atan2 in1 3 + in1 4 + hypot", NULL, err);
    ASSERT(g && g->num_roots == 4);
    double zero[VS] = {0};
    double* ins[] = { zero };
    dsp_graph_process(g, ins, 1, outs, 4, VS);
    ASSERT_NEAR(o[0][0], tan(0.5), 1e-12);
    ASSERT_NEAR(o[1][0], M_PI / 4, 1e-12);
    ASSERT_NEAR(o[2][0], atan2(1, -1), 1e-12);
    ASSERT_NEAR(o[3][0], 5.0, 1e-12);
    dsp_graph_free(g);
    g = try_compile("3 4 hypot", NULL, err);
    ASSERT(g && g->root[0]->type == DSP_CONST);
    dsp_graph_free(g);
    PASS();
}

/* ==== A1: comb / allpass ==== */

TEST(comb_impulse_response) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("1 impulse 10 0.5 0 comb", NULL, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 1.0, 1e-12);
    ASSERT_NEAR(out[5], 0.0, 1e-12);
    ASSERT_NEAR(out[10], 0.5, 1e-12);
    ASSERT_NEAR(out[20], 0.25, 1e-12);
    ASSERT_NEAR(out[30], 0.125, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(comb_feedback_clamped) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("1 impulse 10 5 0 comb", NULL, err);
    ASSERT(g != NULL);
    ASSERT(peak_after(g, 0, 200) <= 1.0 + 1e-9);
    dsp_graph_free(g);
    PASS();
}

TEST(allpass_impulse_response) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("1 impulse 10 0.5 allpass", NULL, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], -0.5, 1e-12);
    ASSERT_NEAR(out[10], 0.75, 1e-12);
    ASSERT_NEAR(out[20], 0.375, 1e-12);
    /* allpass preserves energy: sum of squares -> 1 */
    double e = 0.0;
    for (int b = 0; b < 50; b++) {
        for (int i = 0; i < VS; i++) e += out[i] * out[i];
        run_blocks(g, NULL, out, 1);
    }
    ASSERT_NEAR(e, 1.0, 1e-6);
    dsp_graph_free(g);
    PASS();
}

/* ==== A1: adsr ==== */

TEST(adsr_stages) {
    char err[DSP_ERR_BUF];
    /* attack 10 samples, decay 10 samples to 0.5, release 20 samples */
    dsp_graph* g = try_compile("in1 10 sr / 10 sr / 0.5 20 sr / adsr", NULL, err);
    ASSERT(g != NULL);
    double gate[VS], out[VS];
    for (int i = 0; i < VS; i++) gate[i] = (i < 40) ? 1.0 : 0.0;
    run_blocks(g, gate, out, 1);
    /* segment boundaries may land one sample late: 10 * (inv_sr / a) is
     * inexact, so allow one decay step (0.05) after the attack */
    ASSERT_NEAR(out[0], 0.0, 1e-12);
    ASSERT_NEAR(out[5], 0.5, 1e-9);
    ASSERT_NEAR(out[10], 1.0, 1e-9);
    ASSERT_NEAR(out[15], 0.75, 0.05 + 1e-9);
    ASSERT_NEAR(out[22], 0.5, 1e-9);
    ASSERT_NEAR(out[39], 0.5, 1e-9);
    ASSERT_NEAR(out[50], 0.25, 1e-9);   /* release from 0.5 over 20 samples */
    ASSERT_NEAR(out[60], 0.0, 1e-9);
    ASSERT_NEAR(out[63], 0.0, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(adsr_retrigger_from_current_level) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("in1 10 sr / 10 sr / 0.5 100 sr / adsr", NULL, err);
    ASSERT(g != NULL);
    double gate[VS], out[VS];
    for (int i = 0; i < VS; i++) gate[i] = (i < 30 || i >= 40) ? 1.0 : 0.0;
    run_blocks(g, gate, out, 1);
    /* re-attack starts from the release level, no jump to 0 */
    for (int i = 41; i < VS; i++)
        ASSERT(out[i] >= out[40] - 1e-12);
    ASSERT(out[40] > 0.4);
    dsp_graph_free(g);
    PASS();
}

/* ==== band-limited oscillators ==== */

/* RMS error against the ideal band-limited waveform (harmonics below Nyquist) */
static double bl_error(const char* expr, double f, int square)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile(expr, SR, VS, NULL, err, DSP_ERR_BUF);
    if (!g) return -1.0;
    double out[VS], e = 0.0;
    long n = 0;
    for (int b = 0; b < 32; b++) {
        run_blocks(g, NULL, out, 1);
        for (int i = 0; i < VS; i++, n++) {
            double p = fmod(f * (double)n / SR, 1.0), ideal = 0.0;
            for (int k = 1; k * f < SR / 2; k++) {
                if (square && k % 2 == 0) continue;
                double s = sin(2.0 * M_PI * k * p) / k;
                ideal += square ? (4.0 / M_PI) * s : -(2.0 / M_PI) * s;
            }
            e += (out[i] - ideal) * (out[i] - ideal);
        }
    }
    dsp_graph_free(g);
    return sqrt(e / n);
}

TEST(sawbl_less_aliasing) {
    double naive = bl_error("3000 saw", 3000, 0);
    double bl = bl_error("3000 sawbl", 3000, 0);
    ASSERT(naive > 0 && bl > 0);
    ASSERT(bl < 0.5 * naive);
    PASS();
}

TEST(pulsebl_less_aliasing) {
    double naive = bl_error("3000 0.5 pulse", 3000, 1);
    double bl = bl_error("3000 0.5 pulsebl", 3000, 1);
    ASSERT(naive > 0 && bl > 0);
    ASSERT(bl < 0.5 * naive);
    PASS();
}

TEST(sawbl_matches_naive_low_freq) {
    char err[DSP_ERR_BUF];
    dsp_graph* a = try_compile("100 saw", NULL, err);
    dsp_graph* b = try_compile("100 sawbl", NULL, err);
    ASSERT(a && b);
    double oa[VS], ob[VS];
    run_blocks(a, NULL, oa, 1);
    run_blocks(b, NULL, ob, 1);
    /* away from the wrap, the correction is zero */
    for (int i = 5; i < VS; i++)
        ASSERT_NEAR(oa[i], ob[i], 1e-12);
    dsp_graph_free(a);
    dsp_graph_free(b);
    PASS();
}

/* ==== syncphasor / impulse / counter ==== */

TEST(syncphasor_resets) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("100 in1 syncphasor", NULL, err);
    ASSERT(g != NULL);
    double trig[VS] = {0}, out[VS];
    trig[32] = 1.0;
    run_blocks(g, trig, out, 1);
    ASSERT(out[31] > 0.0);
    ASSERT_NEAR(out[32], 0.0, 1e-12);
    ASSERT_NEAR(out[33], 100.0 / SR, 1e-12);
    dsp_graph_free(g);
    PASS();
}

TEST(impulse_period) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("sr 16 / impulse", NULL, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    for (int i = 0; i < VS; i++)
        ASSERT_NEAR(out[i], (i % 16 == 0) ? 1.0 : 0.0, 0);
    dsp_graph_free(g);
    PASS();
}

TEST(counter_wraps) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("sr 16 / impulse 3 counter", NULL, err);
    ASSERT(g != NULL);
    double out[VS];
    run_blocks(g, NULL, out, 1);
    ASSERT_NEAR(out[0], 0.0, 0);
    ASSERT_NEAR(out[15], 0.0, 0);
    ASSERT_NEAR(out[16], 1.0, 0);
    ASSERT_NEAR(out[32], 2.0, 0);
    ASSERT_NEAR(out[48], 0.0, 0);
    dsp_graph_free(g);
    PASS();
}

/* ==== follow / RBJ / ladder ==== */

TEST(follow_attack_release) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("in1 0 0.001 follow", NULL, err);
    ASSERT(g != NULL);
    double in[VS], out[VS];
    for (int i = 0; i < VS; i++) in[i] = (i < 10) ? -1.0 : 0.0;
    run_blocks(g, in, out, 1);
    ASSERT_NEAR(out[0], 1.0, 1e-12);          /* instant attack, rectified */
    ASSERT_NEAR(out[10], exp(-1.0 / (0.001 * SR)), 1e-12);
    ASSERT(out[63] < out[20]);
    dsp_graph_free(g);
    PASS();
}

static double eq_gain(const char* expr)
{
    char err[DSP_ERR_BUF];
    dsp_graph* g = dsp_compile(expr, SR, VS, NULL, err, DSP_ERR_BUF);
    if (!g) return -1.0;
    double pk = peak_after(g, 200, 50);
    dsp_graph_free(g);
    return pk;
}

TEST(rbj_eq_gains) {
    double a = pow(10.0, 12.0 / 20.0);
    ASSERT_NEAR(eq_gain("1000 sinosc 1000 1 12 peq"), a, 0.02 * a);
    ASSERT_NEAR(eq_gain("5000 sinosc 1000 1 12 peq"), 1.0, 0.15);
    ASSERT_NEAR(eq_gain("50 sinosc 1000 0.707 12 lowshelf"), a, 0.05 * a);
    ASSERT_NEAR(eq_gain("15000 sinosc 1000 0.707 12 lowshelf"), 1.0, 0.05);
    ASSERT_NEAR(eq_gain("15000 sinosc 1000 0.707 12 highshelf"), a, 0.05 * a);
    ASSERT_NEAR(eq_gain("50 sinosc 1000 0.707 12 highshelf"), 1.0, 0.05);
    PASS();
}

TEST(ladder_lowpass_bounded) {
    /* drive at 0.1: the input tanh saturates full-scale signals */
    double lo = eq_gain("50 sinosc 0.1 * 1000 0 ladder");
    double hi = eq_gain("10000 sinosc 0.1 * 1000 0 ladder");
    ASSERT(lo > 0.098 && lo <= 0.1);
    ASSERT(hi < 0.001);
    /* self-oscillating resonance stays bounded */
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("noise 0.1 * 1000 1.2 ladder", NULL, err);
    ASSERT(g != NULL);
    ASSERT(peak_after(g, 0, 200) <= 1.0);
    dsp_graph_free(g);
    PASS();
}

/* ==== noise colours ==== */

TEST(noise_colours_ordered) {
    double w = diff_ratio("noise");
    double p = diff_ratio("pink");
    double b = diff_ratio("brown");
    ASSERT_NEAR(w, 2.0, 0.1);
    ASSERT(p > 0 && p < 0.8 * w);
    ASSERT(b > 0 && b < 0.2 * p);
    PASS();
}

TEST(brown_bounded) {
    char err[DSP_ERR_BUF];
    dsp_graph* g = try_compile("brown", NULL, err);
    ASSERT(g != NULL);
    ASSERT(peak_after(g, 0, 2000) < 1.0);
    dsp_graph_free(g);
    PASS();
}

TEST(prelude_scale_smoothstep_pluck) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    ASSERT(dsp_func_define(&ft, "scale",
        "let | oh ol ih il x | x il - ih il - / oh ol - * ol +", NULL, 0));
    ASSERT(dsp_func_define(&ft, "smoothstep",
        "let | e1 e0 x | x e0 - e1 e0 - / 0 1 clip let t t t * 3 2 t * - *", NULL, 0));
    ASSERT(dsp_func_define(&ft, "pluck",
        "let | f t | t 0.002 decay noise * sr f / 0.995 0.3 comb", NULL, 0));
    char err[DSP_ERR_BUF];
    double o[4][VS];
    double* outs[] = { o[0], o[1], o[2], o[3] };
    dsp_graph* g = try_compile("0.5 0 1 100 200 scale "
                               "-1 0 1 smoothstep 0.5 0 1 smoothstep 2 0 1 smoothstep", &ft, err);
    ASSERT(g && g->num_roots == 4);
    dsp_graph_process(g, NULL, 0, outs, 4, VS);
    ASSERT_NEAR(o[0][0], 150.0, 1e-12);
    ASSERT_NEAR(o[1][0], 0.0, 1e-12);
    ASSERT_NEAR(o[2][0], 0.5, 1e-12);
    ASSERT_NEAR(o[3][0], 1.0, 1e-12);
    dsp_graph_free(g);
    g = try_compile("1 impulse 220 pluck", &ft, err);
    ASSERT(g != NULL);
    double pk = peak_after(g, 0, 20);
    ASSERT(pk > 0.01 && pk < 10.0);
    dsp_graph_free(g);
    PASS();
}

TEST(svf_zero_q_finite) {
    char err[DSP_ERR_BUF];
    const char* exprs[] = { "noise 1000 0 svflp", "noise 1000 0 svfhp",
                            "noise 1000 -1 svfbp", "noise 1000 0 svfnotch" };
    for (int e = 0; e < 4; e++) {
        dsp_graph* g = try_compile(exprs[e], NULL, err);
        ASSERT(g != NULL);
        double out[VS];
        for (int b = 0; b < 100; b++) {
            run_blocks(g, NULL, out, 1);
            for (int i = 0; i < VS; i++)
                ASSERT(isfinite(out[i]));
        }
        dsp_graph_free(g);
    }
    PASS();
}

#ifdef DSP_EXAMPLES_DIR
/* load examples/<name> into ft; returns definitions loaded, or -1 */
static int load_example(dsp_func_table* ft, const char* name, char* err)
{
    char path[1024];
    snprintf(path, sizeof path, "%s/%s", DSP_EXAMPLES_DIR, name);
    FILE* f = fopen(path, "rb");
    if (!f) { snprintf(err, DSP_ERR_BUF, "cannot open %s", path); return -1; }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    rewind(f);
    char* text = malloc(len + 1);
    if (!text) { fclose(f); return -1; }
    size_t got = fread(text, 1, len, f);
    fclose(f);
    text[got] = '\0';
    int n = dsp_func_load_text(ft, text, err, DSP_ERR_BUF);
    free(text);
    return n;
}

/* the shipped .dsp files load together and every definition compiles */
TEST(example_files_compile) {
    static dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    int a = load_example(&ft, "prelude.dsp", err);
    if (a <= 0) printf("\n    %s ", err);
    ASSERT(a > 0);
    int b = load_example(&ft, "drums.dsp", err);
    if (b <= 0) printf("\n    %s ", err);
    ASSERT(b > 0);
    ASSERT(ft.count == a + b);   /* no name collisions between the files */

    for (int i = 0; i < ft.count; i++) {
        /* five inputs cover the largest arity in the files */
        char expr[DSP_FUNC_NAME_LEN + 32];
        snprintf(expr, sizeof expr, "in1 in2 in3 in4 in5 %s", ft.funcs[i].name);
        dsp_graph* g = try_compile(expr, &ft, err);
        if (!g) printf("\n    %s: %s ", ft.funcs[i].name, err);
        ASSERT(g != NULL);
        dsp_graph_free(g);
    }
    PASS();
}

/* sample indices of nonzero output over nsamp samples */
static int onsets(dsp_graph* g, int* idx, int max, int nsamp)
{
    double out[VS];
    int k = 0;
    for (int b = 0; b * VS < nsamp; b++) {
        run_blocks(g, NULL, out, 1);
        for (int i = 0; i < VS; i++)
            if (out[i] != 0.0 && k < max) idx[k++] = b * VS + i;
    }
    return k;
}

TEST(euclid_patterns) {
    static dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    ASSERT(load_example(&ft, "drums.dsp", err) > 0);
    int idx[32];
    /* steps are 16 samples long; E(3,8) = x..x..x. */
    dsp_graph* g = try_compile("sr 16 / impulse 8 3 0 euclid", &ft, err);
    ASSERT(g != NULL);
    ASSERT(onsets(g, idx, 32, 128) == 3);
    ASSERT(idx[0] == 0 && idx[1] == 48 && idx[2] == 96);
    dsp_graph_free(g);
    /* E(5,8), Bresenham rotation: x.x.xx.x */
    g = try_compile("sr 16 / impulse 8 5 0 euclid", &ft, err);
    ASSERT(g != NULL);
    ASSERT(onsets(g, idx, 32, 128) == 5);
    ASSERT(idx[0] == 0 && idx[1] == 32 && idx[2] == 64 && idx[3] == 80 && idx[4] == 112);
    dsp_graph_free(g);
    /* rotate 6 gives Bjorklund's canonical E(5,8), the cinquillo: x.xx.xx. */
    g = try_compile("sr 16 / impulse 8 5 6 euclid", &ft, err);
    ASSERT(g != NULL);
    ASSERT(onsets(g, idx, 32, 128) == 5);
    ASSERT(idx[0] == 0 && idx[1] == 32 && idx[2] == 48 && idx[3] == 80 && idx[4] == 96);
    dsp_graph_free(g);
    /* rotate 1 shifts E(3,8) one step later: .x..x..x */
    g = try_compile("sr 16 / impulse 8 3 1 euclid", &ft, err);
    ASSERT(g != NULL);
    ASSERT(onsets(g, idx, 32, 128) == 3);
    ASSERT(idx[0] == 16 && idx[1] == 64 && idx[2] == 112);
    dsp_graph_free(g);
    /* the pattern repeats: second cycle matches the first */
    g = try_compile("sr 16 / impulse 8 3 0 euclid", &ft, err);
    ASSERT(g != NULL);
    ASSERT(onsets(g, idx, 32, 256) == 6);
    ASSERT(idx[3] == 128 && idx[4] == 176 && idx[5] == 224);
    dsp_graph_free(g);
    PASS();
}

TEST(drum_voices) {
    static dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    ASSERT(load_example(&ft, "drums.dsp", err) > 0);
    const char* voices[] = { "kick", "snare", "hat", "openhat", "clap", "120 tom", "cowbell", "rim" };
    for (int v = 0; v < 8; v++) {
        char expr[64];
        snprintf(expr, sizeof expr, "0.25 impulse %s", voices[v]);   /* one hit per 4 s */
        dsp_graph* g = try_compile(expr, &ft, err);
        if (!g) printf("\n    %s: %s ", voices[v], err);
        ASSERT(g != NULL);
        double out[VS], pk = 0.0, late = 0.0;
        for (int b = 0; b < (int)(1.5 * SR / VS); b++) {
            run_blocks(g, NULL, out, 1);
            for (int i = 0; i < VS; i++) {
                ASSERT(isfinite(out[i]));
                double a = fabs(out[i]);
                if (b * VS < SR / 2) { if (a > pk) pk = a; }
                else if (b * VS >= SR && a > late) late = a;
            }
        }
        if (!(pk > 0.3 && pk < 1.0 && late < 0.1 * pk))
            printf("\n    %s: peak %g, after 1 s %g ", voices[v], pk, late);
        ASSERT(pk > 0.3 && pk < 1.0);       /* audible, no clipping */
        ASSERT(late < 0.1 * pk);            /* decays */
        dsp_graph_free(g);
    }
    PASS();
}

TEST(drum_beat_compiles) {
    static dsp_func_table ft;
    dsp_func_table_init(&ft);
    char err[DSP_ERR_BUF];
    ASSERT(load_example(&ft, "prelude.dsp", err) > 0);
    ASSERT(load_example(&ft, "drums.dsp", err) > 0);
    dsp_graph* g = try_compile(
        "120 4 clock let c "
        "c 16 4 0 euclid kick "
        "c 16 2 4 euclid snare + "
        "c 16 11 0 euclid hat 0.5 * + "
        "c 16 3 2 euclid clap 0.5 * + "
        "0.5 *", &ft, err);
    if (!g) printf("\n    %s ", err);
    ASSERT(g != NULL);
    ASSERT(g->num_roots == 1);
    double pk = peak_after(g, 0, (int)(2.0 * SR / VS));   /* one bar at 120 BPM */
    ASSERT(pk > 0.2 && pk < 1.5);
    dsp_graph_free(g);
    PASS();
}
#endif


/* ---- editor blocks (dsp_code_split) ---- */

TEST(code_split_defs_and_expr) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    const char* text =
        "# header\n"
        "def double dup +   # trailing comment\n"
        "  21\n"
        "\n"
        "double  # tail\n";
    char expr[256], err[DSP_ERR_BUF];
    int n = dsp_code_split(&ft, text, expr, sizeof expr, err, DSP_ERR_BUF);
    ASSERT(n == 1);
    ASSERT(ft.count == 1);
    ASSERT(strcmp(expr, "21 double") == 0);

    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_with_funcs_and_process(expr, &ft, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 42.0, 1e-10);
    dsp_graph_free(g);
    PASS();
}

TEST(code_split_defs_only) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char expr[64], err[DSP_ERR_BUF];
    int n = dsp_code_split(&ft, "def a 1\r\ndef\tb 2\ndef param gain 0.5\n", expr, sizeof expr, err, DSP_ERR_BUF);
    ASSERT(n == 3);
    ASSERT(ft.count == 2);
    ASSERT(ft.param_count == 1);
    ASSERT(expr[0] == '\0');
    PASS();
}

TEST(code_split_bad_def_is_atomic) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char expr[64], err[DSP_ERR_BUF];
    ASSERT(dsp_code_split(&ft, "def keep 1\n", expr, sizeof expr, err, DSP_ERR_BUF) == 1);
    int n = dsp_code_split(&ft, "def a 1\n1 2 +\ndef\n", expr, sizeof expr, err, DSP_ERR_BUF);
    ASSERT(n == -1);
    ASSERT(strstr(err, "line 3") != NULL);
    ASSERT(strstr(err, "missing function name") != NULL);
    ASSERT(ft.count == 1);
    ASSERT(expr[0] == '\0');
    PASS();
}

TEST(code_split_expr_too_long) {
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    char expr[8], err[DSP_ERR_BUF];
    ASSERT(dsp_code_split(&ft, "1 2\n3", expr, sizeof expr, err, DSP_ERR_BUF) == 0);
    ASSERT(strcmp(expr, "1 2 3") == 0);
    ASSERT(dsp_code_split(&ft, "1 2 3\n4 5 6", expr, sizeof expr, err, DSP_ERR_BUF) == -1);
    ASSERT(strstr(err, "line 2") != NULL);
    ASSERT(expr[0] == '\0');
    PASS();
}

/* ---- host tables (peek, wave, play) and voices ---- */

/* fake host: up to 4 named tables over static float arrays */
typedef struct {
    const char* name;
    float*      data;
    long        frames;
    long        channels;
    double      sr;
    int         missing;    /* lock returns NULL */
    int         locks, unlocks;
} fake_table;

static fake_table fake_tabs[4];
static int fake_acquired, fake_released, fake_fail_acquire;

static void* fake_acquire(void* host, const char* name)
{
    (void)host;
    if (fake_fail_acquire) return NULL;
    for (int i = 0; i < 4; i++)
        if (fake_tabs[i].name && strcmp(fake_tabs[i].name, name) == 0) {
            fake_acquired++;
            return &fake_tabs[i];
        }
    return NULL;
}
static void fake_release(void* host, void* h) { (void)host; (void)h; fake_released++; }
static const float* fake_lock(void* h, long* frames, long* channels, double* sr)
{
    fake_table* t = (fake_table*)h;
    if (t->missing) return NULL;
    t->locks++;
    *frames = t->frames;
    *channels = t->channels;
    *sr = t->sr;
    return t->data;
}
static void fake_unlock(void* h) { ((fake_table*)h)->unlocks++; }

static const dsp_table_host fake_host = { NULL, fake_acquire, fake_release, fake_lock, fake_unlock };

/* tbl: 4 frames mono 0 10 20 30; st: 3 frames stereo, channel 1 = 1 2 3 */
static float tbl_data[4] = { 0, 10, 20, 30 };
static float st_data[6] = { 1, -1, 2, -2, 3, -3 };

static void fake_reset(void)
{
    memset(fake_tabs, 0, sizeof(fake_tabs));
    fake_tabs[0] = (fake_table){ "tbl", tbl_data, 4, 1, SR, 0, 0, 0 };
    fake_tabs[1] = (fake_table){ "st", st_data, 3, 2, SR, 0, 0, 0 };
    fake_acquired = fake_released = fake_fail_acquire = 0;
}

static dsp_graph* compile_tables(const char* expr, int voice, int voices)
{
    char err[DSP_ERR_BUF];
    dsp_compile_options o = { voice, voices, &fake_host };
    dsp_graph* g = dsp_compile_ex(expr, SR, VS, NULL, &o, err, DSP_ERR_BUF);
    if (!g) printf("\n    compile error: %s ", err);
    return g;
}

TEST(peek_interpolates_and_clamps) {
    fake_reset();
    double out[VS];
    double* outs[] = { out };
    const double idx[] = { 0, 1, 1.5, 2.25, 3, 7, -2 };
    const double want[] = { 0, 10, 15, 22.5, 30, 30, 0 };
    for (int k = 0; k < 7; k++) {
        char expr[64];
        snprintf(expr, sizeof expr, "%g peek tbl", idx[k]);
        dsp_graph* g = compile_tables(expr, 0, 1);
        ASSERT(g != NULL);
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
        ASSERT_NEAR(out[0], want[k], 1e-9);
        ASSERT_NEAR(out[VS - 1], want[k], 1e-9);
        dsp_graph_free(g);
    }
    /* stereo table: channel 1 only */
    dsp_graph* g = compile_tables("1.5 peek st", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out[0], 2.5, 1e-9);
    dsp_graph_free(g);
    ASSERT(fake_tabs[0].locks == fake_tabs[0].unlocks);
    ASSERT(fake_acquired == fake_released);
    PASS();
}

TEST(wave_wraps_interpolation) {
    fake_reset();
    double out[VS];
    double* outs[] = { out };
    /* phase * 4 frames; 0.875 -> frame 3.5, halfway from 30 back to 0 */
    const double ph[] = { 0, 0.25, 0.375, 0.875, 1.25, -0.25 };
    const double want[] = { 0, 10, 15, 15, 10, 30 };
    for (int k = 0; k < 6; k++) {
        char expr[64];
        snprintf(expr, sizeof expr, "%g wave tbl", ph[k]);
        dsp_graph* g = compile_tables(expr, 0, 1);
        ASSERT(g != NULL);
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
        ASSERT_NEAR(out[0], want[k], 1e-9);
        dsp_graph_free(g);
    }
    PASS();
}

TEST(play_trigger_rate_end_retrigger) {
    fake_reset();
    double out[VS];
    double* outs[] = { out };
    /* impulse at 1 Hz: one trigger on sample 0 of the first block */
    dsp_graph* g = compile_tables("1 impulse 0.5 play tbl", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    /* rate 0.5: position 3.5 is inside [0, 4) and holds the last frame; 4 is past the end */
    const double want[] = { 0, 5, 10, 15, 20, 25, 30, 30, 0 };
    for (int i = 0; i < 9; i++)
        ASSERT_NEAR(out[i], want[i], 1e-9);
    dsp_graph_free(g);

    /* no trigger yet: silent */
    g = compile_tables("0 1 play tbl", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    for (int i = 0; i < VS; i++)
        ASSERT(out[i] == 0.0);
    dsp_graph_free(g);

    /* retrigger: 16 Hz impulse at sr 44100 has period ~2756 samples; use a
     * square gate from a fast phasor instead: rising edges every 8 samples */
    g = compile_tables("5512.5 phasor 0.5 lt 1 play tbl", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    /* gate high on samples 0..3, low 4..7, high again at 8: restarts */
    ASSERT_NEAR(out[0], 0, 1e-9);
    ASSERT_NEAR(out[3], 30, 1e-9);
    ASSERT_NEAR(out[4], 0, 1e-9);      /* past the end */
    ASSERT_NEAR(out[8], 0, 1e-9);      /* restarted at frame 0 */
    ASSERT_NEAR(out[9], 10, 1e-9);
    dsp_graph_free(g);
    PASS();
}

TEST(play_scales_by_table_sr) {
    fake_reset();
    fake_tabs[0].sr = SR / 2;      /* half-rate table: rate 1 advances 0.5 frame */
    double out[VS];
    double* outs[] = { out };
    dsp_graph* g = compile_tables("1 impulse 1 play tbl", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out[1], 5, 1e-9);
    ASSERT_NEAR(out[2], 10, 1e-9);
    dsp_graph_free(g);
    PASS();
}

TEST(table_missing_gives_zeros) {
    fake_reset();
    fake_tabs[0].missing = 1;
    double out[VS];
    double* outs[] = { out };
    const char* exprs[] = { "2 peek tbl", "0.5 wave tbl", "1 impulse 1 play tbl" };
    for (int k = 0; k < 3; k++) {
        dsp_graph* g = compile_tables(exprs[k], 0, 1);
        ASSERT(g != NULL);
        for (int i = 0; i < VS; i++) out[i] = 99;
        dsp_graph_process(g, NULL, 0, outs, 1, VS);
        for (int i = 0; i < VS; i++)
            ASSERT(out[i] == 0.0);
        dsp_graph_free(g);
    }
    ASSERT(fake_tabs[0].unlocks == 0);
    PASS();
}

TEST(table_resized_between_blocks) {
    fake_reset();
    double out[VS];
    double* outs[] = { out };
    dsp_graph* g = compile_tables("3 peek tbl", 0, 1);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out[0], 30, 1e-9);
    fake_tabs[0].frames = 2;           /* shrunk: index 3 clamps to frame 1 */
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out[0], 10, 1e-9);
    fake_tabs[0].frames = 0;           /* empty: zeros, and still unlocked */
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT(out[0] == 0.0);
    ASSERT(fake_tabs[0].locks == fake_tabs[0].unlocks);
    dsp_graph_free(g);
    PASS();
}

TEST(table_compile_errors_release) {
    char err[DSP_ERR_BUF];
    fake_reset();
    dsp_compile_options o = { 0, 1, &fake_host };
    /* acquire fails */
    fake_fail_acquire = 1;
    ASSERT(dsp_compile_ex("0 peek tbl", SR, VS, NULL, &o, err, DSP_ERR_BUF) == NULL);
    ASSERT(strstr(err, "tbl") != NULL);
    fake_fail_acquire = 0;
    /* acquired, then underflow (play needs 2): released */
    ASSERT(dsp_compile_ex("0 play tbl", SR, VS, NULL, &o, err, DSP_ERR_BUF) == NULL);
    /* acquired twice, then an unknown token */
    ASSERT(dsp_compile_ex("0 peek tbl 0 wave st + bogus", SR, VS, NULL, &o, err, DSP_ERR_BUF) == NULL);
    ASSERT(fake_acquired == 3);
    ASSERT(fake_released == 3);
    /* missing name */
    ASSERT(dsp_compile_ex("0 peek", SR, VS, NULL, &o, err, DSP_ERR_BUF) == NULL);
    ASSERT(dsp_compile_ex("0 peek 5", SR, VS, NULL, &o, err, DSP_ERR_BUF) == NULL);
    /* no tables: an error, not a crash */
    ASSERT(dsp_compile("0 peek tbl", SR, VS, NULL, err, DSP_ERR_BUF) == NULL);
    ASSERT(strstr(err, "peek") != NULL);
    /* keywords cannot be rebound */
    dsp_func_table ft;
    dsp_func_table_init(&ft);
    ASSERT(!dsp_func_define(&ft, "wave", "1", err, DSP_ERR_BUF));
    /* voice is a builtin: a def shadows it, a header param cannot take it */
    ASSERT(!dsp_func_define(&ft, "param", "voices 1", err, DSP_ERR_BUF));
    ASSERT(dsp_func_define(&ft, "voice", "7", err, DSP_ERR_BUF));
    {
        dsp_compile_options v3 = { 3, 4, NULL };
        dsp_graph* gv = dsp_compile_ex("voice voices", SR, VS, &ft, &v3, err, DSP_ERR_BUF);
        ASSERT(gv != NULL);
        ASSERT(gv->root[0]->state.constant == 7.0);
        ASSERT(gv->root[1]->state.constant == 4.0);
        dsp_graph_free(gv);
        gv = dsp_compile_ex("1 let voices voices", SR, VS, NULL, &v3, err, DSP_ERR_BUF);
        ASSERT(gv != NULL);
        ASSERT(gv->root[0]->state.constant == 1.0);
        dsp_graph_free(gv);
    }
    ASSERT(dsp_compile("1 let play play", SR, VS, NULL, err, DSP_ERR_BUF) == NULL);
    /* a def body cannot take its caller's token as the name */
    ASSERT(dsp_func_define(&ft, "rd", "peek", err, DSP_ERR_BUF));
    ASSERT(dsp_compile_ex("0 rd tbl", SR, VS, &ft, &o, err, DSP_ERR_BUF) == NULL);
    ASSERT(fake_released == fake_acquired);
    PASS();
}

TEST(voice_tokens_fold) {
    char err[DSP_ERR_BUF];
    double out[VS];
    double* outs[] = { out };
    dsp_compile_options o = { 2, 5, NULL };
    dsp_graph* g = dsp_compile_ex("voice 10 * voices +", SR, VS, NULL, &o, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, outs, 1, VS);
    ASSERT_NEAR(out[0], 25, 1e-12);
    ASSERT(g->root[0]->type == DSP_CONST);
    dsp_graph_free(g);
    /* defaults: voice 0, voices 1 */
    g = dsp_compile("voice voices", SR, VS, NULL, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    ASSERT(g->root[0]->state.constant == 0.0);
    ASSERT(g->root[1]->state.constant == 1.0);
    dsp_graph_free(g);
    PASS();
}

TEST(noise_decorrelates_voices) {
    char err[DSP_ERR_BUF];
    double a[VS], b[VS], c[VS];
    double* oa[] = { a };
    double* ob[] = { b };
    double* oc[] = { c };
    dsp_compile_options v0 = { 0, 2, NULL }, v1 = { 1, 2, NULL };
    const char* exprs[] = { "noise", "pink", "brown", "1000 dust" };
    for (int k = 0; k < 4; k++) {
        dsp_graph* g0 = dsp_compile_ex(exprs[k], SR, VS, NULL, &v0, err, DSP_ERR_BUF);
        dsp_graph* g1 = dsp_compile_ex(exprs[k], SR, VS, NULL, &v1, err, DSP_ERR_BUF);
        dsp_graph* gd = dsp_compile(exprs[k], SR, VS, NULL, err, DSP_ERR_BUF);
        ASSERT(g0 && g1 && gd);
        dsp_graph_process(g0, NULL, 0, oa, 1, VS);
        dsp_graph_process(g1, NULL, 0, ob, 1, VS);
        dsp_graph_process(gd, NULL, 0, oc, 1, VS);
        ASSERT(memcmp(a, c, sizeof a) == 0);
        ASSERT(memcmp(a, b, sizeof a) != 0);
        dsp_graph_free(g0);
        dsp_graph_free(g1);
        dsp_graph_free(gd);
    }
    /* voice 0 keeps the old seed: node 1, 0x12345678ABCDEF01 ^ GOLDEN */
    uint64_t x = 0x12345678ABCDEF01ULL ^ 0x9E3779B97F4A7C15ULL;
    x ^= x << 13; x ^= x >> 7; x ^= x << 17;
    dsp_graph* g = dsp_compile_ex("noise", SR, VS, NULL, &v0, err, DSP_ERR_BUF);
    ASSERT(g != NULL);
    dsp_graph_process(g, NULL, 0, oa, 1, VS);
    ASSERT(a[0] == (double)(int64_t)x / (double)INT64_MAX);
    dsp_graph_free(g);
    PASS();
}

TEST(func_table_text_round_trip) {
    char err[DSP_ERR_BUF];
    dsp_func_table ft, back;
    dsp_func_table_init(&ft);
    dsp_func_table_init(&back);
    ASSERT(dsp_func_define(&ft, "param", "cut 0.1", err, DSP_ERR_BUF));
    ASSERT(dsp_func_define(&ft, "param", "freq 440", err, DSP_ERR_BUF));
    ASSERT(dsp_func_define(&ft, "osc2", "dup 1.003 * sinosc swap sinosc + 0.5 *", err, DSP_ERR_BUF));
    ASSERT(dsp_func_define(&ft, "lp", "cut 1000 * 0.707 svflp", err, DSP_ERR_BUF));
    char text[4096];
    int n = dsp_func_table_text(&ft, text, sizeof text);
    ASSERT(n == (int)strlen(text));
    ASSERT(strncmp(text, "def param cut ", 14) == 0);
    ASSERT(dsp_func_load_text(&back, text, err, DSP_ERR_BUF) == 4);
    ASSERT(back.param_count == 2 && back.count == 2);
    for (int i = 0; i < 2; i++) {
        ASSERT(strcmp(back.params[i].name, ft.params[i].name) == 0);
        ASSERT(back.params[i].deflt == ft.params[i].deflt);
        ASSERT(strcmp(back.funcs[i].name, ft.funcs[i].name) == 0);
        ASSERT(strcmp(back.funcs[i].body, ft.funcs[i].body) == 0);
    }
    /* empty table */
    dsp_func_table_init(&back);
    ASSERT(dsp_func_table_text(&back, text, sizeof text) == 0 && text[0] == '\0');
    /* does not fit: -1 and "" */
    ASSERT(dsp_func_table_text(&ft, text, n) == -1);
    ASSERT(text[0] == '\0');
    ASSERT(dsp_func_table_text(&ft, text, n + 1) == n);
    /* a default that would not print back is refused */
    ASSERT(!dsp_func_define(&ft, "param", "big 1e999", err, DSP_ERR_BUF));
    ASSERT(strstr(err, "finite") != NULL);
    PASS();
}

/* ---- vocabulary (dsp_builtin_name) ---- */

TEST(builtin_names_compile) {
    int count = 0, saw_add = 0, saw_sinosc = 0, saw_in8 = 0, saw_tables = 0, saw_voice = 0;
    int n_in = 0;
    const char* name;
    for (int i = 0; (name = dsp_builtin_name(i, &n_in)) != NULL; i++) {
        count++;
        ASSERT(name[0] != '\0');
        for (int j = 0; j < i; j++)
            ASSERT(strcmp(dsp_builtin_name(j, NULL), name) != 0);
        saw_add |= strcmp(name, "add") == 0;
        saw_sinosc |= strcmp(name, "sinosc") == 0;
        saw_in8 |= strcmp(name, "in8") == 0;
        saw_tables += !strcmp(name, "peek") || !strcmp(name, "wave") || !strcmp(name, "play");
        saw_voice += !strcmp(name, "voice") || !strcmp(name, "voices");
        if (n_in < 0)
            continue;
        /* every op with a fixed arity compiles given that many constants */
        char expr[128] = "";
        for (int k = 0; k < n_in; k++)
            strcat(expr, "0.5 ");
        strcat(expr, name);
        int is_table = !strcmp(name, "peek") || !strcmp(name, "wave") || !strcmp(name, "play");
        if (is_table) {
            fake_reset();
            strcat(expr, " tbl");
        }
        char err[DSP_ERR_BUF];
        dsp_compile_options o = { 0, 1, &fake_host };
        dsp_graph* g = dsp_compile_ex(expr, SR, VS, NULL, is_table ? &o : NULL, err, DSP_ERR_BUF);
        if (!g)
            printf("\n    %s: %s ", expr, err);
        ASSERT(g != NULL);
        dsp_graph_free(g);
    }
    ASSERT(saw_add && saw_sinosc && saw_in8);
    ASSERT(saw_tables == 3 && saw_voice == 2);
    ASSERT(count > 60);
    ASSERT(dsp_builtin_name(-1, NULL) == NULL);
    ASSERT(dsp_builtin_name(count, NULL) == NULL);
    PASS();
}

TEST(format_number) {
    char b[40];
    struct { double v; const char* text; } cases[] = {
        {0.123456789, "0.123456789"}, {0.1, "0.1"}, {220.0, "220.0"},
        {-2.5, "-2.5"}, {0.0, "0.0"}, {1e20, "1e+20"}, {1e-7, "1e-07"},
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        dsp_format_number(b, sizeof b, cases[i].v);
        ASSERT(strcmp(b, cases[i].text) == 0);
    }
    /* every double reads back exactly, and the parser takes the text */
    double vs[] = {1.0 / 3.0, M_PI, 1e-300, 123456.789012345678, -0.0000123};
    for (size_t i = 0; i < sizeof vs / sizeof vs[0]; i++) {
        dsp_format_number(b, sizeof b, vs[i]);
        ASSERT(strtod(b, NULL) == vs[i]);
        ASSERT(strpbrk(b, ".e") != NULL);
    }
    dsp_format_number(b, sizeof b, 0.123456789);
    char expr[64];
    snprintf(expr, sizeof expr, "%s 1000000 * 123456 -", b);
    double out_buf[VS];
    double* outs[] = { out_buf };
    dsp_graph* g = compile_and_process(expr, outs, 1);
    ASSERT(g != NULL);
    ASSERT_NEAR(out_buf[0], 0.789, 1e-6); /* 6 digits would give 1.0 */
    dsp_graph_free(g);
    PASS();
}

int main(void)
{
    printf("dsp_graph tests:\n\n");
    run_test_format_number();

    /* compilation */
    run_test_compile_const();
    run_test_compile_empty_fails();
    run_test_compile_unknown_token_fails();
    run_test_compile_stack_underflow();

    /* basic math */
    run_test_process_const();
    run_test_process_add();
    run_test_process_sub();
    run_test_process_mul();
    run_test_process_div();
    run_test_process_div_by_zero();
    run_test_process_neg_literal();
    run_test_process_pow();
    run_test_process_mod();
    run_test_process_min_max();
    run_test_process_clip();
    run_test_process_mix();

    /* unary math */
    run_test_process_abs();
    run_test_process_neg();
    run_test_process_floor_ceil_round();
    run_test_process_sign();
    run_test_process_comparisons();
    run_test_process_trig();
    run_test_process_wrap();
    run_test_process_mtof_ftom();
    run_test_process_db2a_a2db();

    /* stack */
    run_test_stack_dup();
    run_test_stack_swap();
    run_test_stack_pop();
    run_test_stack_over();
    run_test_stack_rot();

    /* generators */
    run_test_process_sinosc();
    run_test_process_phasor();
    run_test_process_noise();
    run_test_process_noise_independent();
    run_test_process_pink();
    run_test_process_pink_independent();
    run_test_process_dust();
    run_test_process_dust_independent();
    run_test_process_tri();
    run_test_process_saw();
    run_test_process_pulse();

    /* envelope */
    run_test_process_decay();
    run_test_process_line();
    run_test_process_ar();

    /* filters */
    run_test_process_onepole();
    run_test_process_lag();
    run_test_process_slew();
    run_test_process_biquad();
    run_test_process_hp1();
    run_test_process_svflp_atten();
    run_test_process_svfhp_atten();
    run_test_process_svfbp_atten();
    run_test_process_svfnotch();

    /* delay */
    run_test_process_delay();
    run_test_process_delay_multi_sample();
    run_test_process_delayf_integer();
    run_test_process_delayf_fractional();
    run_test_delay_one_sample();
    run_test_delay_near_max();
    run_test_delayf_near_max();
    run_test_delayc_integer();
    run_test_delayc_fractional();
    run_test_delayc_near_max();

    /* input */
    run_test_process_input();

    /* multi-output */
    run_test_multi_output_two();
    run_test_multi_output_three();
    run_test_multi_output_silence_extra();
    run_test_multi_output_too_many_fails();

    /* feedback */
    run_test_feedback_basic();
    run_test_feedback_compile_check();

    /* let bindings */
    run_test_let_basic();
    run_test_let_multi_output();
    run_test_let_multiple_bindings();
    run_test_let_shadow();
    run_test_let_underflow_fails();
    run_test_let_missing_name_fails();

    /* multi-name let */
    run_test_let_multi_basic();
    run_test_let_multi_three();
    run_test_let_multi_single_bar();
    run_test_let_multi_missing_bar();
    run_test_let_multi_underflow();
    run_test_let_multi_empty();

    /* constant folding */
    run_test_fold_basic_math();
    run_test_fold_chain();
    run_test_fold_mtof();
    run_test_fold_no_fold_stateful();
    run_test_fold_partial();
    run_test_fold_let_reuse();
    run_test_fold_comparisons();

    /* aliases */
    run_test_alias_add();
    run_test_alias_lerp();
    run_test_alias_drop();

    /* edge cases */
    run_test_process_sah();
    run_test_process_sah_rising_edge();
    run_test_process_latch();
    run_test_process_latch_zero_hold();
    run_test_graph_free_null();

    /* compile-time functions */
    run_test_func_basic();
    run_test_func_nested();
    run_test_func_with_let();
    run_test_func_undefined_fails();
    run_test_func_recursion_depth();
    run_test_func_table_helpers();
    run_test_func_body_too_long();
    run_test_func_name_too_long();

    /* file loading (dsp_func_load_text) */
    run_test_load_text_basic();
    run_test_load_text_comments();
    run_test_load_text_bad_line();
    run_test_load_text_missing_body();
    run_test_load_text_integration();
    run_test_load_text_prelude();
    run_test_load_text_crlf();
    run_test_load_text_empty();

    /* editor blocks and vocabulary */
    run_test_code_split_defs_and_expr();
    run_test_code_split_defs_only();
    run_test_code_split_bad_def_is_atomic();
    run_test_code_split_expr_too_long();
    run_test_builtin_names_compile();

    /* review follow-up */
    run_test_slot_basic();
#ifndef _WIN32
    run_test_slot_replace_waits_for_audio();
    run_test_slot_stress_swap();
#endif
    run_test_fbwrite_duplicate_bus_fails();
    run_test_let_shadows_builtin();
    run_test_let_reserved_name_fails();
    run_test_def_shadows_builtin();
    run_test_def_reserved_name_fails();
    run_test_def_let_scoped();
    run_test_def_let_lexical();
    run_test_def_let_caller_restored();
    run_test_def_trailing_keyword_fails();
    run_test_def_complete_let_still_works();
    run_test_param_default_and_binding();
    run_test_param_set_smooths_to_target();
    run_test_param_reuse_and_conflict();
    run_test_param_inherit();
    run_test_header_param_visible_in_def();
    run_test_header_param_one_object();
    run_test_header_param_listed_unused();
    run_test_header_param_lookup_order();
    run_test_header_param_body_validation();
    run_test_header_param_number_text();
    run_test_param_reset_to_defaults();
    run_test_param_reset_one();
    run_test_header_param_def_name_clash();
    run_test_header_param_redeclare();
    run_test_header_param_undef_clear();
    run_test_header_param_load_text();
    run_test_units_sr_ms();
    run_test_stack_nip_tuck_dup2();
    run_test_math_tan_atan_atan2_hypot();
    run_test_comb_impulse_response();
    run_test_comb_feedback_clamped();
    run_test_allpass_impulse_response();
    run_test_adsr_stages();
    run_test_adsr_retrigger_from_current_level();
    run_test_sawbl_less_aliasing();
    run_test_pulsebl_less_aliasing();
    run_test_sawbl_matches_naive_low_freq();
    run_test_syncphasor_resets();
    run_test_impulse_period();
    run_test_counter_wraps();
    run_test_follow_attack_release();
    run_test_rbj_eq_gains();
    run_test_ladder_lowpass_bounded();
    run_test_noise_colours_ordered();
    run_test_brown_bounded();
    run_test_prelude_scale_smoothstep_pluck();
    run_test_svf_zero_q_finite();

    /* host tables and voices */
    run_test_peek_interpolates_and_clamps();
    run_test_wave_wraps_interpolation();
    run_test_play_trigger_rate_end_retrigger();
    run_test_play_scales_by_table_sr();
    run_test_table_missing_gives_zeros();
    run_test_table_resized_between_blocks();
    run_test_table_compile_errors_release();
    run_test_voice_tokens_fold();
    run_test_noise_decorrelates_voices();
    run_test_func_table_text_round_trip();
#ifdef DSP_EXAMPLES_DIR
    run_test_example_files_compile();
    run_test_euclid_patterns();
    run_test_drum_voices();
    run_test_drum_beat_compiles();
#endif

    printf("\n%d tests: %d passed, %d failed\n",
           tests_run, tests_passed, tests_failed);

    return tests_failed > 0 ? 1 : 0;
}
