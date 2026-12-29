#include <cerastes.h>
#include <limits.h>
#define DEFINE_CLAMP(name, T, lo, hi) \
    static T clamp_##name(T v) { return v < (lo) ? (lo) : v > (hi) ? (hi) : v; }
DEFINE_CLAMP(pct, int, 0, 100)
DEFINE_CLAMP(s16, int, SHRT_MIN, SHRT_MAX)
DEFINE_CLAMP(pos, long, 1, LONG_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
