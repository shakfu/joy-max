/*
 *  joy_max_bridge.h -- Bridge header for using Joy internals in Max externals
 *
 *  Handles the naming conflict between Joy's error() and Max SDK's error(),
 *  and provides access to JoyContext internals for stack inspection.
 *
 *  Usage: Include Max headers FIRST, then include this header.
 *  Do NOT include globals.h directly.
 */
#ifndef JOY_MAX_BRIDGE_H
#define JOY_MAX_BRIDGE_H

#include <stdio.h>
#include <string.h>
#include <stddef.h>

/* Max SDK defines error() as a logging function.
 * Joy's globals.h declares error(pEnv, char*) for parse errors.
 * Rename Joy's error to avoid the conflict. */
#define error joy_internal_error
#include "globals.h"
#undef error

/* The define above also renames Env's `error` member. */
#define JM_ENV_ERROR(env) ((env)->joy_internal_error)

/* jm_message -- msg into buf without the newline Joy ends it with */
static inline const char* jm_message(const char* msg, char* buf, size_t n)
{
    size_t len;

    snprintf(buf, n, "%s", msg ? msg : "(null)");
    len = strlen(buf);
    while (len && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        buf[--len] = '\0';
    return buf;
}

/* Time limit of a new [joy] or [joy~] eval, in ms; the @timeout default */
#define JOY_DEFAULT_TIMEOUT_MS 1000

/* JoyContext definition (mirrors src/joy.c) so we can access env */
struct JoyContext {
    Env env;
    JoyIO* io;
    JoyResult last_result;
    size_t gc_count;
};

/* Helper: get the internal Env pointer from a JoyContext */
static inline pEnv joy_get_env(JoyContext* ctx) {
    return &((struct JoyContext*)ctx)->env;
}

/*
 * joy_eval_keep -- every statement of `source`, results kept on the stack.
 *
 * Unlike joy_eval_string, the program is popped before it runs, so its
 * results stay on the stack. A definition resets the stack, as in Joy. Reads
 * to the end of `source` and drops what is unread after an error. Text after
 * the last '.' runs as if a '.' followed it.
 * Returns the first runtime error, or the last syntax error, or JOY_OK.
 * As joy_eval_string, an outermost call sets the GC stack bottom, starts
 * the time limit (joy_set_time_limit) and bounds recursion by this thread's
 * stack.
 */
static inline JoyResult joy_eval_keep(JoyContext* ctx, const char* source)
{
    if (!ctx || !source)
        return JOY_ERROR_RUNTIME;

    pEnv env = &ctx->env;
    EnvScanner* scan = &env->scanner;
    char frame;
    if (scan->eval_depth++ == 0) {
        bottom_of_stack = &frame;
        gc_ctx_set_stack_bottom(gc_get_default_context(), &frame);
        arm_limits(env);
    }
    const unsigned char outer_mode = scan->endmode;
    const Operator outer_sym = scan->sym;
    const int outer_level = scan->endlevel;
    const int outer_push = scan->endpush;
    const int outer_code = JM_ENV_ERROR(env).code;
    jmp_buf outer_jmp;
    memcpy(outer_jmp, env->error_jmp, sizeof(jmp_buf));

    if (!scan->srcfile)
        inilinebuffer(env);
    const int base = vec_size(env->pushback);
    /* read order: source, "\n.\n" */
    vec_push(env->pushback, '\n');
    vec_push(env->pushback, '.');
    vec_push(env->pushback, '\n');
    for (size_t i = strlen(source); i > 0; i--)
        vec_push(env->pushback, source[i - 1]);

    scan->endmode = EVAL_STRING;
    scan->endlevel = scan->ilevel;
    scan->endpush = base;
    scan->sym = '.';
    JM_ENV_ERROR(env).code = JOY_OK;

    JoyResult result;
    int err = setjmp(env->error_jmp);
    if (!err) {
        int ch = getch(env);
        for (;;) {
            ch = getsym(env, ch);
            if (scan->sym == '.')
                continue; /* empty statement */
            if (scan->sym == LIBRA || scan->sym == HIDE || scan->sym == MODULE_ ||
                scan->sym == PRIVATE || scan->sym == PUBLIC || scan->sym == CONST_) {
                /* As repl: the GC traces only from roots, so a body must sit
                 * below mem_low. inimem1 also resets the stack. */
                if (scan->eval_depth > 1)
                    raise_error(env, JOY_ERROR_RUNTIME, "outermost eval", "definition");
                inimem1(env, 1);
                ch = compound_def(env, ch);
                inimem2(env);
            } else {
                ch = readterm(env, ch);
                if (env->stck && nodetype(env->stck) == LIST_) {
                    env->prog = nodevalue(env->stck).lis; /* a GC root */
                    env->stck = nextnode1(env->stck);
                    exec_term(env, env->prog);
                }
            }
        }
    }
    switch (err) {
    case ABORT_EOI:
        result = (JoyResult)JM_ENV_ERROR(env).code;
        break;
    case ABORT_QUIT:
        result = JOY_ERROR_QUIT;
        break;
    default:
        result = JM_ENV_ERROR(env).code ? (JoyResult)JM_ENV_ERROR(env).code : JOY_ERROR_ABORT;
        break;
    }

    if (vec_size(env->pushback) > base)
        vec_setsize(env->pushback, base);
    scan->endmode = outer_mode;
    scan->sym = outer_sym;
    scan->endlevel = outer_level;
    scan->endpush = outer_push;
    memcpy(env->error_jmp, outer_jmp, sizeof(jmp_buf));
    JM_ENV_ERROR(env).code = outer_code;
    if (--scan->eval_depth == 0) {
        bottom_of_stack = NULL;
        gc_ctx_set_stack_bottom(gc_get_default_context(), NULL);
        env->config.deadline_ns = 0;
        env->config.stack_floor = NULL;
    }
    ctx->last_result = result;
    return result;
}

#endif /* JOY_MAX_BRIDGE_H */
