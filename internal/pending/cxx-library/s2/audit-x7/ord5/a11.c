#include <cerastes.h>
#include <limits.h>
#define MIN2(a, b) ((a) < (b) ? (a) : (b))
#define SUM(...) SUM_(__VA_ARGS__, 0, 0)
#define SUM_(a, b, ...) ((a) + (b))
#define REG(n, v) static int reg_##n(void) { return v; }
REG(a, MIN2(INT_MAX, 3))
REG(b, SUM(SHRT_MAX, 1))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
