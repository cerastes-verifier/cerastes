#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define CONCAT_(a, b) a##b
#define CONCAT(a, b) CONCAT_(a, b)
#define UNIQUE(p) CONCAT(p, 1)
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
int f(int x)
    CERASTES_ENSURES(r, r >= 0 && r <= SHRT_MAX)
{
    int CONCAT(tmp, 1) = CLAMP(x, 0, SHRT_MAX);
    assert(tmp1 <= SHRT_MAX);
    return tmp1;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
