#include <cerastes.h>
#include <limits.h>
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(v, lo, hi) MIN(MAX(v, lo), hi)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    typeof(int) x = CLAMP(70000, SHRT_MIN, SHRT_MAX);
    return x == SHRT_MAX && MIN(INT_MAX, 3) == 3;
}
