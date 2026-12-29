#include <cerastes.h>
#include <limits.h>
#define RANGE(n, lo, hi) static int in_##n(long v) { return v >= lo && v <= hi; }
RANGE(i8, SCHAR_MIN, SCHAR_MAX)
RANGE(i16, SHRT_MIN, SHRT_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
