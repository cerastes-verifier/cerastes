#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define HEX0(x) CAT(x, 0)
#define APPLY(f, x) f(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return APPLY(HEX0, SHRT_MAX) == 327670;
}
