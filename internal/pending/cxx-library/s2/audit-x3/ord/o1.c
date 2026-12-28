#include <cerastes.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdbool.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define STRINGIFY_(x) #x
#define STRINGIFY(x) STRINGIFY_(x)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define UNIQUE(p) CAT(p, __LINE__)
#define FIELD(t, n) t m_##n
#if INT_MAX < 2147483647 || CHAR_BIT != 8
#error small
#endif
#if UINT_MAX != 0xffffffffu || LONG_MAX < 2147483647L || SIZE_MAX < 65535
#error small
#endif
#if FLT_RADIX != 2 || DBL_MANT_DIG != 53 || DBL_DIG != 15 || LDBL_MANT_DIG < 53
#error float
#endif
struct P { FIELD(int, x); FIELD(int, y); };
static int clamp(int v)
    CERASTES_ENSURES(r, r <= INT_MAX - 1)
{
    int CAT(tmp, 1) = MIN(v, INT_MAX - 1);
    return MAX(tmp1, INT_MIN + 1);
}
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
    struct P p = {.m_x = 1, .m_y = 2};
    int64_t big = INT64_C(5);
    uint32_t u = UINT32_MAX;
    uint8_t b = UINT8_MAX;
    if (big > INT64_MAX - 1) return 1;
    if (u != UINT_MAX || b != UCHAR_MAX) return 2;
    if (clamp(p.m_x) == INT_MAX) return 3;
    return 0;
}
