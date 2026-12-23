#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 2);
int f(void)
{
    int k = ({ int r = 1; CERASTES_GHOST(r = 2); r; });
    return k;
}
