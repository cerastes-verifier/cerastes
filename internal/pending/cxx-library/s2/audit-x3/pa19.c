#include <cerastes.h>
#include <limits.h>
#define C3 %:%:
#define CC(a, b) a %:%: b
#define CAT(a,b) CC(a,b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(SHRT_MAX, 0) == 327670;
}
