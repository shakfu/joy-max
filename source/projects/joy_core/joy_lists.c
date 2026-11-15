/*
 *  joy_lists.c -- copy numbers between C arrays and Joy stack values
 *
 *  Lists, not native vectors: Joy's list words (map, vscale, v+) reject
 *  vectors, and vlinspace returns a list.
 */
#include <limits.h>

#include "globals.h"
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
