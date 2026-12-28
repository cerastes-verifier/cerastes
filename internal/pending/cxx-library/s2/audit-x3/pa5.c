#include <cerastes.h>
#include <limits.h>
#define E(x, ...) __VA_OPT__(x) ## 0
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return E(SHRT_MAX, 1) == 327670;
}
