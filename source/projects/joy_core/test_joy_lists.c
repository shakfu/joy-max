/*
 *  test_joy_lists.c -- jm_push_list / jm_numbers_len / jm_numbers_read
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "joy/joy.h"
#include "joy_max_bridge.h"
#include "joy_lists.h"

static int failed = 0;

#define CHECK(cond) do { \
    if (!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); failed++; } \
} while (0)

static JoyContext* new_ctx(void)
{
    JoyConfig config = {0};
    return joy_create(&config);
}

static void test_roundtrip_and_map(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    double in[3] = {1.0, -2.5, 4.0};
    CHECK(jm_push_list(env, in, 3));
    CHECK(jm_numbers_len(env, env->stck) == 3);
    double out[3];
    jm_numbers_read(env, env->stck, out, 3);
    CHECK(out[0] == 1.0 && out[1] == -2.5 && out[2] == 4.0);

    /* the pushed value is an ordinary list: Joy list words accept it */
    CHECK(joy_eval_keep(ctx, "[0.5 *] map .") == JOY_OK);
    CHECK(jm_numbers_len(env, env->stck) == 3);
    jm_numbers_read(env, env->stck, out, 3);
    CHECK(out[0] == 0.5 && out[1] == -1.25 && out[2] == 2.0);
    joy_destroy(ctx);
}

static void test_large_survives_gc(void)
{
    /* 1M samples, then enough allocation to force collections */
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    long n = 1L << 20;
    double* in = malloc(n * sizeof(double));
    for (long i = 0; i < n; i++)
        in[i] = sin(0.001 * i);
    CHECK(jm_push_list(env, in, n));
    CHECK(jm_push_list(env, in, n));          /* second channel */
    CHECK(joy_eval_keep(ctx, "[] 300000 [0 swap cons] times pop .") == JOY_OK);
    CHECK(joy_gc_count(ctx) > 0);
    double* out = malloc(n * sizeof(double));
    for (int ch = 0; ch < 2; ch++) {
        Index v = ch == 0 ? env->stck : nextnode1(env->stck);
        CHECK(jm_numbers_len(env, v) == n);
        jm_numbers_read(env, v, out, n);
        long bad = 0;
        for (long i = 0; i < n; i++)
            bad += out[i] != in[i];
        CHECK(bad == 0);
    }
    free(in);
    free(out);
    joy_destroy(ctx);
}

static void test_numbers_len_types(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    struct { const char* src; long len; } cases[] = {
        {"[1 2 3] .", 3},          /* integers count */
        {"[1.5 2] .", 2},
        {"[] .", 0},
        {"v[1 2] .", 2},           /* native vector */
        {"[1 \"a\"] .", -1},       /* non-number element */
        {"[[1] 2] .", -1},
        {"5 .", -1},               /* not a list */
        {"\"abc\" .", -1},
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        joy_stack_clear(ctx);
        CHECK(joy_eval_keep(ctx, cases[i].src) == JOY_OK);
        long got = jm_numbers_len(env, env->stck);
        if (got != cases[i].len)
            printf("  case %s: got %ld want %ld\n", cases[i].src, got, cases[i].len);
        CHECK(got == cases[i].len);
    }
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "[1 2.5] .") == JOY_OK);
    double out[2];
    jm_numbers_read(env, env->stck, out, 2);
    CHECK(out[0] == 1.0 && out[1] == 2.5);
    CHECK(jm_numbers_len(env, 0) == -1);
    CHECK(jm_push_list(env, out, -1) == 0);
    CHECK(jm_push_list(env, out, 0) && jm_numbers_len(env, env->stck) == 0);
    joy_destroy(ctx);
}

/* top of stack as an integer, or -999 */
static long top_int(pEnv env)
{
    if (!env->stck || nodetype(env->stck) != INTEGER_)
        return -999;
    return (long)nodevalue(env->stck).num;
}

static void test_eval_keep(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);

    /* every statement runs; results stay on the stack */
    CHECK(joy_eval_keep(ctx, "1 2 + .\n# comment\n10 4 - .") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 2);
    CHECK(top_int(env) == 6);

    /* a definition, then a use of it, in one block */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "DEFINE sq == dup * .\n7 sq .") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 49);

    /* statements share the stack: what `joy` builds from `1 2 + . 10 *` */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "1 2 + . 10 * .") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 30);

    /* text after the last '.' runs as a statement */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "2 3 * . 4 5 +") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 2);
    CHECK(top_int(env) == 9);

    /* nothing is left in the pushback for the next eval */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "42 .") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 42);

    /* a runtime error drops the rest of the block */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "pop .\n5 .") != JOY_OK);
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "8 .") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 8);

    /* A defined body survives collections, in the same block and in a later
     * one. It was allocated above mem_low, so the first GC lost it. */
    const char* def = "DEFINE ramp == dup size 50.0 / 1.0 - 0.2 * swons .\n";
    const char* use = "[] 1000 [ramp] times size .";
    char both[256];
    snprintf(both, sizeof both, "%s%s", def, use);
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, both) == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 1000);
    CHECK(joy_eval_keep(ctx, def) == JOY_OK);
    CHECK(joy_eval_keep(ctx, use) == JOY_OK);
    CHECK(top_int(env) == 1000);

    /* a definition resets the stack, as in Joy */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "1 2 . DEFINE three == 3 . three") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 1);
    CHECK(top_int(env) == 3);

    /* empty and comment-only blocks */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "") == JOY_OK);
    CHECK(joy_eval_keep(ctx, "# only a comment\n") == JOY_OK);
    CHECK(joy_stack_depth(ctx) == 0);
    joy_destroy(ctx);
}

int main(void)
{
    test_roundtrip_and_map();
    test_large_survives_gc();
    test_numbers_len_types();
    test_eval_keep();
    printf("joy_lists tests: %s\n", failed ? "FAILED" : "passed");
    return failed != 0;
}
