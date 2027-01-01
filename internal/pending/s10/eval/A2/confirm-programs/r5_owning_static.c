#include <cerastes.h>
int *get(CERASTES_OWNING int *p, int c)
CERASTES_ENSURES(r, r == 0 || cerastes_owns(*r))
{
    static int a;
    return c ? p : &a;
}
