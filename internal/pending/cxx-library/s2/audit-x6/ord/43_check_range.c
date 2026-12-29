#include <cerastes.h>
#include <limits.h>
#define CHECK_RANGE(v, T) ((v) >= T##_MIN && (v) <= T##_MAX)
#define IN(v, lo, hi) ((v) >= (lo) && (v) <= (hi))
int f(int x)
    CERASTES_ENSURES(r, r == (x >= SHRT_MIN && x <= SHRT_MAX))
{
    return CHECK_RANGE(x, SHRT);
}
int g(int x)
    CERASTES_ENSURES(r, r == IN(x, SHRT_MIN, SHRT_MAX))
{
    return IN(x, SHRT_MIN, SHRT_MAX) && CHECK_RANGE(x, INT);
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
