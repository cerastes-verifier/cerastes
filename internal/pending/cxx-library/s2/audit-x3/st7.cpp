#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    if constexpr (sizeof(XS(SHRT_MAX)) == 6) { return 1; } else { return 2; }
}
