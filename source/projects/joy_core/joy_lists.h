/*
 *  joy_lists.h -- copy numbers between C arrays and Joy stack values
 *
 *  Used by joy~ for getbuf/putbuf. No Max dependency, so it is tested on its
 *  own (test_joy_lists.c). Include after joy_max_bridge.h or globals.h.
 */
#ifndef JOY_LISTS_H
#define JOY_LISTS_H

/* Push v[0..n-1] as a list of floats. Returns 0 if n is negative or too big. */
int jm_push_list(pEnv env, const double* v, long n);

/* Element count of a list of numbers or a vector; -1 for any other value. */
long jm_numbers_len(pEnv env, Index node);

/* Copy the n numbers of a value that jm_numbers_len accepted into out. */
void jm_numbers_read(pEnv env, Index node, double* out, long n);

#endif /* JOY_LISTS_H */
