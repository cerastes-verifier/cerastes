#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define TYPES(X) X(i8, signed char, SCHAR_MIN, SCHAR_MAX) X(i16, short, SHRT_MIN, SHRT_MAX) X(i32, int, INT_MIN, INT_MAX)
#define DEF(n, T, lo, hi) T neg_##n(T v) CERASTES_REQUIRES(v > lo) CERASTES_ENSURES(r, r == -v) { return (T)-v; }
TYPES(DEF)
int main(void) { return 0; }
