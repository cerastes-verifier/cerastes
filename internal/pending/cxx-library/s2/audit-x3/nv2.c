#include <cerastes.h>
#include <stdlib.h>
#define K(...) (1 __VA_OPT__(+ 1))
#define KK(x) K(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return KK(__attribute_nonstring__);
}
