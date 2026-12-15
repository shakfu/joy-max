/*
 *  joy_lists.c -- copy numbers between C arrays and Joy stack values
 *
 *  Lists, not native vectors: Joy's list words (map, vscale, v+) reject
 *  vectors, and vlinspace returns a list.
 */
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "joy_max_bridge.h"
#include "joy_lists.h"

int jm_push_list(pEnv env, const double* v, long n)
{
    if (n < 0 || n >= INT_MAX)
        return 0;
    /* Built from the tail: newnode keeps r and a LIST_ value across a collection.
     * Reserving first collects once rather than once per heap doubling. */
    ensure_capacity(env, (int)n + 1);
    Index list = 0;
    for (long i = n; i-- > 0;)
        list = FLOAT_NEWNODE(v[i], list);
    env->stck = LIST_NEWNODE(list, env->stck);
    return 1;
}

long jm_numbers_len(pEnv env, Index node)
{
    (void)env;
    if (!node)
        return -1;
    if (nodetype(node) == VECTOR_) {
        VectorData* vec = nodevalue(node).vec;
        return vec ? vec->len : 0;
    }
    if (nodetype(node) != LIST_)
        return -1;
    long n = 0;
    for (Index t = nodevalue(node).lis; t; t = nextnode1(t)) {
        int typ = nodetype(t);
        if (typ != FLOAT_ && typ != INTEGER_)
            return -1;
        n++;
    }
    return n;
}

void jm_numbers_read(pEnv env, Index node, double* out, long n)
{
    (void)env;
    if (nodetype(node) == VECTOR_) {
        for (long i = 0; i < n; i++)
            out[i] = nodevalue(node).vec->data[i];
        return;
    }
    long i = 0;
    for (Index t = nodevalue(node).lis; t && i < n; t = nextnode1(t), i++)
        out[i] = nodetype(t) == FLOAT_ ? nodevalue(t).dbl : (double)nodevalue(t).num;
}

static long flatten(pEnv env, Index x, jm_value* out, long n, long k)
{
    jm_value v;

    switch (nodetype(x)) {
    case LIST_:
        for (Index t = nodevalue(x).lis; t; t = nextnode1(t))
            if ((k = flatten(env, t, out, n, k)) < 0)
                return -1;
        return k;
    case VECTOR_: {
        VectorData* vec = nodevalue(x).vec;
        for (long i = 0; vec && i < vec->len; i++, k++)
            if (k < n) {
                out[k].type = 'f';
                out[k].v.f = vec->data[i];
            }
        return k;
    }
    case INTEGER_:
    case CHAR_:
    case BOOLEAN_:
        v.type = 'i';
        v.v.i = nodevalue(x).num;
        break;
    case SET_:
        v.type = 'i';
        v.v.i = (long long)nodevalue(x).set;
        break;
    case FLOAT_:
        v.type = 'f';
        v.v.f = nodevalue(x).dbl;
        break;
    case STRING_:
        v.type = 's';
        v.v.s = GETSTRING(x);
        break;
    case USR_:
        v.type = 's';
        v.v.s = vec_at(env->symtab, nodevalue(x).ent).name;
        break;
    case ANON_FUNCT_:
        v.type = 's';
        v.v.s = procname(env, nodevalue(x).proc, 0);
        break;
    default:
        return -1;
    }
    if (k < n)
        out[k] = v;
    return k + 1;
}

long jm_flatten(pEnv env, Index x, jm_value* out, long n)
{
    return x ? flatten(env, x, out, n, 0) : -1;
}

char* jm_list_text(pEnv env, Index x)
{
    long n = jm_flatten(env, x, NULL, 0);
    if (n < 0)
        return NULL;
    jm_value* v = malloc((n + 1) * sizeof *v);
    if (!v)
        return NULL;
    jm_flatten(env, x, v, n);
    size_t len = 1;
    for (long i = 0; i < n; i++)
        len += (v[i].type == 's' ? strlen(v[i].v.s) : 32) + 1;
    char* text = malloc(len);
    if (text) {
        size_t k = 0;
        text[0] = 0;
        for (long i = 0; i < n; i++)
            k += v[i].type == 'i' ? snprintf(text + k, len - k, i ? " %lld" : "%lld", v[i].v.i)
               : v[i].type == 'f' ? snprintf(text + k, len - k, i ? " %.17g" : "%.17g", v[i].v.f)
                                  : snprintf(text + k, len - k, i ? " %s" : "%s", v[i].v.s);
    }
    free(v);
    return text;
}

/* $name with a non-digit after the $ */
static const char* fill_name(pEnv env, Index x)
{
    if (!x || nodetype(x) != USR_)
        return NULL;
    const char* s = vec_at(env->symtab, nodevalue(x).ent).name;
    return s[0] == '$' && s[1] && !isdigit((unsigned char)s[1]) ? s : NULL;
}

/* X -> B: X is a $name for fill */
static void fillvar_(pEnv env)
{
    if (!env->stck) {
        joy_report_error(env, JOY_ERROR_RUNTIME, "fill: empty stack\n");
        abortexecution_(env, ABORT_RETRY);
    }
    int yes = fill_name(env, env->stck) != NULL;
    env->stck = BOOLEAN_NEWNODE(yes, nextnode1(env->stck));
}

/* X -> : raise "$name left no value" */
static void fillnone_(pEnv env)
{
    char msg[256];
    const char* s = fill_name(env, env->stck);
    snprintf(msg, sizeof msg, "fill: %s left no value\n", s ? s : "$name");
    joy_report_error(env, JOY_ERROR_RUNTIME, msg);
    abortexecution_(env, ABORT_RETRY);
}

/* In Joy, so the interpreter roots every list while the $names run. */
static const char* fill_joy =
    "DEFINE"
    "  fill == [__fill1] map [] [concat] fold ;"
    "  __fill1 == [[[list] fill [] cons]"
    "              [[__fillvar] __fillrun]"
    "              [[] cons]] cond ;"
    "  __fillrun == dup name 1 drop intern [] cons [] swap infra"
    "               [null] [pop __fillnone] [swap pop [] swap [swons] step] ifte .";

int jm_add_fill(JoyContext* ctx)
{
    return joy_add_builtin(ctx, "__fillvar", fillvar_)
        && joy_add_builtin(ctx, "__fillnone", fillnone_)
        && joy_eval_keep(ctx, fill_joy) == JOY_OK;
}
