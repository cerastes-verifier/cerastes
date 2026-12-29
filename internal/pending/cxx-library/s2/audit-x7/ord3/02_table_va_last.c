#include <cerastes.h>
#include <limits.h>
#define TYPES(X, ...) X(i8, SCHAR_MIN, SCHAR_MAX, __VA_ARGS__) X(i32, INT_MIN, INT_MAX, __VA_ARGS__)
#define FIT(n, lo, hi, q) static q fits_##n(long v) { return v >= lo && v <= hi; }
TYPES(FIT, int)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
