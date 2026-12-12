/*
 *  module  : iolib.c
 *  version : 1.0
 *  date    : 01/20/26
 *
 *  I/O abstraction layer for embedding support.
 *  Functions check for callbacks and fall back to stdio if not set.
 */
#include "globals.h"
#include <stdarg.h>

/*
 * joy_getchar - read a single character from input.
 * Uses callback if set, otherwise reads from stdin.
 */
int joy_getchar(pEnv env)
{
    if (env->io.read_char) {
        return env->io.read_char(env->io.user_data);
    } else {
        return getchar();
    }
}

/*
 * joy_getc - read a single character from a file.
 * Uses callback if fp is stdin and callback is set, otherwise uses fgetc.
 */
int joy_getc(pEnv env, FILE* fp)
{
    if (fp == stdin && env->io.read_char) {
        return env->io.read_char(env->io.user_data);
    } else {
        return fgetc(fp);
    }
}

/*
 * Output to stdout goes to whichever callback is set; either one alone
 * receives all of it. write_string takes a C string, so a NUL byte goes to
 * write_char, and is lost without it.
 */
static int to_callback(pEnv env, FILE* fp)
{
    return fp == stdout && (env->io.write_string || env->io.write_char);
}

/* Write len bytes of s, where s[len] is a NUL */
static void out_bytes(pEnv env, const char* s, size_t len, FILE* fp)
{
    size_t i, n;

    if (!to_callback(env, fp)) {
        fwrite(s, 1, len, fp);
        return;
    }
    if (!env->io.write_string) {
        for (i = 0; i < len; i++)
            env->io.write_char(env->io.user_data, (unsigned char)s[i]);
        return;
    }
    for (i = 0; i < len; i += n + 1) {
        if ((n = strlen(s + i)) > 0)
            env->io.write_string(env->io.user_data, s + i);
        if (i + n < len && env->io.write_char)
            env->io.write_char(env->io.user_data, 0);
    }
}

static void out_char(pEnv env, int ch, FILE* fp)
{
    char buf[2] = { (char)ch, 0 };

    if (!to_callback(env, fp))
        putc(ch, fp);
    else if (env->io.write_char)
        env->io.write_char(env->io.user_data, ch);
    else
        out_bytes(env, buf, 1, fp);
}

static void out_vprintf(pEnv env, FILE* fp, const char* fmt, va_list ap)
{
    va_list ap_copy;
    int needed;
    char* buffer;

    va_copy(ap_copy, ap);
    needed = vsnprintf(NULL, 0, fmt, ap_copy);
    va_end(ap_copy);
    if (needed < 0 || !(buffer = malloc((size_t)needed + 1)))
        return;
    vsnprintf(buffer, (size_t)needed + 1, fmt, ap);
    out_bytes(env, buffer, (size_t)needed, fp);
    free(buffer);
}

void joy_putchar(pEnv env, int ch)
{
    PARALLEL_UNSAFE(env);
    out_char(env, ch, stdout);
}

void joy_putc(pEnv env, int ch, FILE* fp)
{
    PARALLEL_UNSAFE(env);
    out_char(env, ch, fp);
}

void joy_fputs(pEnv env, const char* s, FILE* fp)
{
    PARALLEL_UNSAFE(env);
    out_bytes(env, s, strlen(s), fp);
}

void joy_puts(pEnv env, const char* s)
{
    PARALLEL_UNSAFE(env);
    out_bytes(env, s, strlen(s), stdout);
}

/* Write len bytes of s, which may hold NUL bytes */
void joy_fwrite(pEnv env, const char* s, size_t len, FILE* fp)
{
    char* buf;

    PARALLEL_UNSAFE(env);
    if (!to_callback(env, fp)) {
        fwrite(s, 1, len, fp);
        return;
    }
    if ((buf = malloc(len + 1)) != NULL) {
        memcpy(buf, s, len);
        buf[len] = 0;
        out_bytes(env, buf, len, fp);
        free(buf);
    }
}

void joy_fprintf(pEnv env, FILE* fp, const char* fmt, ...)
{
    va_list ap;

    PARALLEL_UNSAFE(env);
    va_start(ap, fmt);
    out_vprintf(env, fp, fmt, ap);
    va_end(ap);
}

void joy_printf(pEnv env, const char* fmt, ...)
{
    va_list ap;

    PARALLEL_UNSAFE(env);
    va_start(ap, fmt);
    out_vprintf(env, stdout, fmt, ap);
    va_end(ap);
}

/*
 * joy_flush - flush output.
 * Only affects stdio; callbacks handle their own buffering.
 */
void joy_flush(pEnv env)
{
    if (!env->io.write_char && !env->io.write_string) {
        fflush(stdout);
    }
    /* Note: If using callbacks, assume the callback handles buffering */
}

/*
 * joy_warning - report a warning via callback or stderr. Unlike an error, it
 * is not recorded: the eval result and the exit status do not change.
 */
void joy_warning(pEnv env, const char* fmt, ...)
{
    va_list ap, ap_copy;
    int needed;
    char* buffer;

    va_start(ap, fmt);
    va_copy(ap_copy, ap);
    needed = vsnprintf(NULL, 0, fmt, ap_copy);
    va_end(ap_copy);
    if (needed < 0 || !(buffer = malloc((size_t)needed + 1))) {
        va_end(ap);
        return;
    }
    vsnprintf(buffer, (size_t)needed + 1, fmt, ap);
    va_end(ap);
    if (env->io.on_error) {
        env->io.on_error(env->io.user_data, JOY_WARNING, buffer,
                         env->scanner.srcfilename, env->scanner.linenum, env->scanner.linepos);
    } else {
        fflush(stdout);
        fputs(buffer, stderr);
    }
    free(buffer);
}

/*
 * joy_report_error - report an error via callback or stderr.
 * This is used for error messages, not for fatal errors that abort.
 */
void joy_report_error(pEnv env, int code, const char* msg)
{
    if (env->io.on_error) {
        env->io.on_error(env->io.user_data, code, msg,
                         env->scanner.srcfilename, env->scanner.linenum, env->scanner.linepos);
    } else {
        /* Default: write to stderr */
        fflush(stdout);
        fprintf(stderr, "%s", msg);
    }

    /* Store error info in env for later retrieval */
    strncpy(env->error.message, msg, sizeof(env->error.message) - 1);
    env->error.message[sizeof(env->error.message) - 1] = '\0';
    env->error.line = env->scanner.linenum;
    env->error.column = env->scanner.linepos;
    env->error.count++;
    env->error.code = code;
}
