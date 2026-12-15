/*
 *  joy_lists.h -- copy numbers between C arrays and Joy stack values
 *
 *  Used by the getbuf/putbuf and out/send words. No Max dependency, so it is
 *  tested on its own (test_joy_lists.c). Include after joy_max_bridge.h or
 *  globals.h.
 */
#ifndef JOY_LISTS_H
#define JOY_LISTS_H

/* Push v[0..n-1] as a list of floats. Returns 0 if n is negative or too big. */
int jm_push_list(pEnv env, const double* v, long n);

/* Element count of a list of numbers or a vector; -1 for any other value. */
long jm_numbers_len(pEnv env, Index node);

/* Copy the n numbers of a value that jm_numbers_len accepted into out. */
void jm_numbers_read(pEnv env, Index node, double* out, long n);

/* One element of a flattened Joy value: 'i' integer, 'f' float, 's' symbol */
typedef struct {
    char type;
    union {
        long long i;
        double f;
        const char* s;
    } v;
} jm_value;

/*
 * Flatten x into out, at most n values. A list or vector flattens in order,
 * nested lists included. Strings and words are symbols; characters, truth
 * values and sets are integers. Returns the total count, which can exceed n
 * (n 0 and out NULL only count), or -1 if x holds another type. Symbol text points into Joy's heap: use it
 * before Joy allocates again.
 */
long jm_flatten(pEnv env, Index x, jm_value* out, long n);

/* x flattened as space-separated text, for the DSP parser. malloc'd; NULL if
 * jm_flatten rejects x or memory runs out. */
char* jm_list_text(pEnv env, Index x);

/*
 * Add the word fill to ctx: L fill -> L', each $name in L (nested lists
 * included) replaced by what name leaves on an empty stack, bottom first.
 * $ before a digit is left alone: $1..$9 belong to Max. Returns 0 on failure.
 */
int jm_add_fill(JoyContext* ctx);

#endif /* JOY_LISTS_H */
