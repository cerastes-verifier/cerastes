#include <cerastes.h>
#include <limits.h>
#define TYPES(X) \
    X(i8, signed char, SCHAR_MIN, SCHAR_MAX) \
    X(i16, short, SHRT_MIN, SHRT_MAX) \
    X(i32, int, INT_MIN, INT_MAX)
#define X(n, t, lo, hi) \
    static int fits_##n(long v) CERASTES_ENSURES(r, r == (v >= lo && v <= hi)) { return v >= lo && v <= hi; }
TYPES(X)
#undef X
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return fits_i8(3);
}
