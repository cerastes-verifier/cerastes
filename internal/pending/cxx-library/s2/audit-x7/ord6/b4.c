#include <cerastes.h>
#include <limits.h>
#define LIMITS_I16 SHRT_MIN, SHRT_MAX
#define LIMITS_I8 SCHAR_MIN, SCHAR_MAX
#define CLAMP_FN_(n, lo, hi) static int clamp_##n(int v) { return v < lo ? lo : v > hi ? hi : v; }
#define CLAMP_FN(n, lim) CLAMP_FN_(n, lim)
CLAMP_FN(i8, LIMITS_I8)
CLAMP_FN(i16, LIMITS_I16)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
