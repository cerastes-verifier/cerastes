#include <cerastes.h>
#include <limits.h>
#define TYPES(X) X(i8, signed char, SCHAR_MIN, SCHAR_MAX) X(i16, short, SHRT_MIN, SHRT_MAX) X(i32, int, INT_MIN, INT_MAX)
#define ENUMERATE(n, t, lo, hi) K_##n,
#define FIT(n, t, lo, hi) static int fits_##n(long v) CERASTES_ENSURES(r, r == (v >= lo && v <= hi)) { return v >= lo && v <= hi; }
#define CASES(n, t, lo, hi) case K_##n: return fits_##n(v);
enum kind { TYPES(ENUMERATE) K_COUNT };
TYPES(FIT)
static int fits(enum kind k, long v) { switch (k) { TYPES(CASES) case K_COUNT: return 0; } return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return fits_i8(3);
}
