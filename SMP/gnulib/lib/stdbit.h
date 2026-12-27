#ifndef SMP_STDBIT_H
#define SMP_STDBIT_H

#include <stdlib.h>

/* Gnulib's hash tables rotate size_t values. */
#ifdef _WIN64
#define stdc_rotate_left(value, shift) _rotl64((value), (shift))
#define stdc_rotate_right(value, shift) _rotr64((value), (shift))
#else
#define stdc_rotate_left(value, shift) _rotl((value), (shift))
#define stdc_rotate_right(value, shift) _rotr((value), (shift))
#endif

#endif
