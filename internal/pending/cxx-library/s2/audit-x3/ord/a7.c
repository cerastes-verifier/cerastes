#include <cerastes.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdbool.h>
#define STRINGIFY_(x) #x
#define STRINGIFY(x) STRINGIFY_(x)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define FIELD_(t, n) t m_##n
#if UINT_MAX != 0xffffffffu || LONG_MAX < 2147483647L || SIZE_MAX < 65535
#error small
#endif
#if FLT_RADIX != 2 || DBL_MANT_DIG != 53 || DBL_DIG != 15 || LDBL_MANT_DIG < 53
#error float
#endif
struct Q { FIELD_(int, x); FIELD_(int, y); };
static int clamp(int v)
    CERASTES_ENSURES(r, r > INT_MIN)
{
    return MAX(v, INT_MIN + 1);
}
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
    struct Q p = {.m_x = 1, .m_y = 2};
    int64_t big = INT64_C(5);
    uint32_t u = UINT32_MAX;
    uint8_t b = UINT8_MAX;
    if (big > INT64_MAX - 1) return 1;
    if (u != UINT_MAX || b != UCHAR_MAX) return 2;
    if (clamp(p.m_x) == INT_MIN) return 3;
    return 0;
}
