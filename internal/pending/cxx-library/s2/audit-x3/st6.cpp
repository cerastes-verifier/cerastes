#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    constexpr int k = XS(SHRT_MAX)[0] == 51;
    return k;
}
