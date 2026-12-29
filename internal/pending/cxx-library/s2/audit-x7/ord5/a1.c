#include <cerastes.h>
#include <limits.h>
#define TYPES(X) X(i8, signed char, SCHAR_MIN, SCHAR_MAX) X(i16, short, SHRT_MIN, SHRT_MAX)
#define FN(n, t, lo, hi) static int fits_##n(long v) { return v >= lo && v <= hi; }
TYPES(FN)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
