#include <cerastes.h>
#include <limits.h>
#define TYPES(X, c) X(c, i8, SCHAR_MIN, SCHAR_MAX) X(c, i16, SHRT_MIN, SHRT_MAX)
#define FIT(q, n, lo, hi) static q fits_##n(long v) { return v >= lo && v <= hi; }
TYPES(FIT, int)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
