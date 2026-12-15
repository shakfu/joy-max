/*
 *  test_joy_lists.c -- jm_push_list / jm_numbers_len / jm_numbers_read
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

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

/* An endless loop stops at the time limit; the next block runs normally */
static void test_eval_keep_timeout(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    joy_set_time_limit(ctx, 50);
    CHECK(joy_eval_keep(ctx, "1 [true] [dup] while .") == JOY_ERROR_TIMEOUT);
    CHECK(env->scanner.eval_depth == 0);
    CHECK(env->config.deadline_ns == 0);
    /* the limit is per block: this one passes several clock reads */
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "0 [10000 <] [1 +] while .") == JOY_OK);
    CHECK(top_int(env) == 10000);
    joy_destroy(ctx);
}

/* Unbounded recursion is an error, not a crash; the next block runs */
static void test_eval_keep_deep_recursion(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    CHECK(joy_eval_keep(ctx, "DEFINE r == 1 r + . r .") == JOY_ERROR_RUNTIME);
    CHECK(env->config.stack_floor == NULL);
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "6 7 * .") == JOY_OK);
    CHECK(top_int(env) == 42);
    joy_destroy(ctx);
}

/* Joy's messages end in a newline; the console and outlet copies do not */
static void test_message_trim(void)
{
    char buf[16];
    CHECK(strcmp(jm_message("bad\n", buf, sizeof buf), "bad") == 0);
    CHECK(strcmp(jm_message("bad\r\n\n", buf, sizeof buf), "bad") == 0);
    CHECK(strcmp(jm_message("ok", buf, sizeof buf), "ok") == 0);
    CHECK(strcmp(jm_message("\n", buf, sizeof buf), "") == 0);
    CHECK(strcmp(jm_message(NULL, buf, sizeof buf), "(null)") == 0);
    CHECK(strcmp(jm_message("0123456789abcdefgh", buf, sizeof buf), "0123456789abcde") == 0);
}

/* As [joy @stdlib basic]: inilib by path, then libload finds the rest in
 * the folder that include added to the search */
static void test_stdlib_basic(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    CHECK(joy_load_stdlib(ctx, JOY_LIB_DIR "/inilib.joy") == JOY_OK);
    CHECK(joy_eval_string(ctx, "basic-libload .") == JOY_OK);
    joy_stack_clear(ctx);
    CHECK(joy_eval_keep(ctx, "_agglib _seqlib _numlib and and .") == JOY_OK);
    CHECK(env->stck && nodetype(env->stck) == BOOLEAN_ && nodevalue(env->stck).num);
    joy_destroy(ctx);
}

/* As jm_search_init and [joy load]: a pushed folder is searched, and a quoted
 * absolute path with a space and an escaped quote is included */
static void test_include_search(void)
{
    const char* dir = TEST_TMP_DIR "/inc dir";
    char path[512];
    mkdir(dir, 0755);
    snprintf(path, sizeof path, "%s/a\"b.joy", dir);
    FILE* fp = fopen(path, "w");
    CHECK(fp != NULL);
    if (!fp)
        return;
    fputs("DEFINE seven == 7 .\n", fp);
    fclose(fp);

    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    vec_push(env->pathnames, (char*)dir);
    CHECK(joy_eval_keep(ctx, "\"a\\\"b.joy\" include . seven .") == JOY_OK);
    CHECK(top_int(env) == 7);
    joy_destroy(ctx);

    ctx = new_ctx();
    env = joy_get_env(ctx);
    char code[600];
    snprintf(code, sizeof code, "\"%s/a\\\"b.joy\" include . seven .", dir);
    CHECK(joy_eval_keep(ctx, code) == JOY_OK);
    CHECK(top_int(env) == 7);
    joy_destroy(ctx);
    remove(path);
}

static void test_flatten(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    jm_value v[8];

    CHECK(joy_eval_keep(ctx, "[param \"freq\" 220 [0.5 'A true]] .") == JOY_OK);
    CHECK(jm_flatten(env, env->stck, v, 8) == 6);
    CHECK(v[0].type == 's' && strcmp(v[0].v.s, "param") == 0);
    CHECK(v[1].type == 's' && strcmp(v[1].v.s, "freq") == 0);
    CHECK(v[2].type == 'i' && v[2].v.i == 220);
    CHECK(v[3].type == 'f' && v[3].v.f == 0.5);
    CHECK(v[4].type == 'i' && v[4].v.i == 'A');
    CHECK(v[5].type == 'i' && v[5].v.i == 1);

    /* a builtin in a quotation flattens to its name */
    CHECK(joy_eval_keep(ctx, "[dup +] .") == JOY_OK);
    CHECK(jm_flatten(env, env->stck, v, 8) == 2);
    CHECK(strcmp(v[0].v.s, "dup") == 0 && strcmp(v[1].v.s, "+") == 0);

    /* the count past n is still reported; nothing past n is written */
    CHECK(joy_eval_keep(ctx, "[1 2 3 4 5] .") == JOY_OK);
    CHECK(jm_flatten(env, env->stck, v, 2) == 5);
    CHECK(jm_flatten(env, env->stck, NULL, 0) == 5);
    CHECK(v[1].v.i == 2);

    CHECK(joy_eval_keep(ctx, "[] .") == JOY_OK);
    CHECK(jm_flatten(env, env->stck, v, 8) == 0);
    CHECK(joy_eval_keep(ctx, "stdin .") == JOY_OK);
    CHECK(jm_flatten(env, env->stck, v, 8) == -1);
    joy_destroy(ctx);
}

static void test_list_text(void)
{
    JoyContext* ctx = new_ctx();
    pEnv env = joy_get_env(ctx);
    char* t;

    CHECK(joy_eval_keep(ctx, "[220 sinosc 0.5 * [wave wt] \"param\" -3] .") == JOY_OK);
    t = jm_list_text(env, env->stck);
    CHECK(t && strcmp(t, "220 sinosc 0.5 * wave wt param -3") == 0);
    free(t);

    /* floats round-trip exactly */
    CHECK(joy_eval_keep(ctx, "[0.1] .") == JOY_OK);
    t = jm_list_text(env, env->stck);
    CHECK(t && strtod(t, NULL) == 0.1);
    free(t);

    CHECK(joy_eval_keep(ctx, "[] .") == JOY_OK);
    t = jm_list_text(env, env->stck);
    CHECK(t && t[0] == 0);
    free(t);

    CHECK(joy_eval_keep(ctx, "stdin .") == JOY_OK);
    CHECK(jm_list_text(env, env->stck) == NULL);
    joy_destroy(ctx);
}

static char fill_err[256];

static void capture_error(void* u, JoyResult r, const char* msg, const char* file, int line, int col)
{
    (void)u; (void)r; (void)file; (void)line; (void)col;
    snprintf(fill_err, sizeof fill_err, "%s", msg);
}

/* the top of the stack equals the Joy value text, by Joy's equal */
static int top_equals(JoyContext* ctx, const char* text)
{
    char src[256];
    snprintf(src, sizeof src, "%s equal .", text);
    pEnv env = joy_get_env(ctx);
    return joy_eval_keep(ctx, src) == JOY_OK && env->stck
        && nodetype(env->stck) == BOOLEAN_ && nodevalue(env->stck).num;
}

static void test_fill(void)
{
    JoyIO io = {0};
    io.on_error = capture_error;
    JoyConfig config = {0};
    config.io = &io;
    JoyContext* ctx = joy_create(&config);
    CHECK(jm_add_fill(ctx));
    CHECK(joy_eval_keep(ctx,
        "DEFINE f == 220 ; pair == 1 2 ; osc == [220 sinosc] ; g == f 2 * ; none == .") == JOY_OK);

    CHECK(joy_eval_keep(ctx, "[param freq $f] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[param freq 220]"));
    /* every value left is inserted, bottom first */
    CHECK(joy_eval_keep(ctx, "[a $pair b] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[a 1 2 b]"));
    /* a list is one value; nested lists are filled */
    CHECK(joy_eval_keep(ctx, "[$osc 0.1 * [y [$g]]] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[[220 sinosc] 0.1 * [y [440]]]"));
    /* left alone: strings, characters, a bare $, and $digit (Max's $1) */
    CHECK(joy_eval_keep(ctx, "[\"$f\" '$ $ $1 x] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[\"$f\" '$ $ $1 x]"));
    CHECK(joy_eval_keep(ctx, "[] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[]"));
    /* looked up when fill runs */
    CHECK(joy_eval_keep(ctx, "DEFINE f == 330 . [$f] fill .") == JOY_OK);
    CHECK(top_equals(ctx, "[330]"));

    fill_err[0] = 0;
    CHECK(joy_eval_keep(ctx, "[$none] fill .") != JOY_OK);
    CHECK(strstr(fill_err, "fill: $none left no value") != NULL);
    /* undefined: with undeferror the word's own error, else no value */
    fill_err[0] = 0;
    CHECK(joy_eval_keep(ctx, "[$nope] fill .") != JOY_OK);
    CHECK(strstr(fill_err, "$nope left no value") != NULL);
    joy_get_env(ctx)->config.undeferror = 1;
    fill_err[0] = 0;
    CHECK(joy_eval_keep(ctx, "[$nope] fill .") != JOY_OK);
    CHECK(strstr(fill_err, "nope") != NULL);
    joy_destroy(ctx);
}

int main(void)
{
    test_roundtrip_and_map();
    test_large_survives_gc();
    test_numbers_len_types();
    test_eval_keep();
    test_eval_keep_timeout();
    test_eval_keep_deep_recursion();
    test_message_trim();
    test_stdlib_basic();
    test_include_search();
    test_flatten();
    test_list_text();
    test_fill();
    printf("joy_lists tests: %s\n", failed ? "FAILED" : "passed");
    return failed != 0;
}
