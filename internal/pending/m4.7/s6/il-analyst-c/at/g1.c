#include <cerastes.h>
#include <stddef.h>
int *f(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s_g;
    return &_Generic(0, default: s_g);
}
