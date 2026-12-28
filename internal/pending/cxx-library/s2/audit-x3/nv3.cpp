#include <cerastes.h>
#include <cstdlib>
#define K(...) (1 __VA_OPT__(+ 1))
#define KK(x) K(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return KK(__LEAF_ATTR);
}
