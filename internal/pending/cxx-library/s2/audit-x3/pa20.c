#include <cerastes.h>
#include <limits.h>
#define T(x) x
#define G(a) T(a ## 0)
#define H(a) G(a)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return H(SHRT_MAX) == 327670;
}
