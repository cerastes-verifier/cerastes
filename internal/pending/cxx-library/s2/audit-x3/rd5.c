#include <cerastes.h>
#include <limits.h>
#define SHRT_MAX __SHRT_MAX__
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(SHRT_MAX, 0) == 327670;
}
