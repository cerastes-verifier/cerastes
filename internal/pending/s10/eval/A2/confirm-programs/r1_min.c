#include <cerastes.h>
int *get(CERASTES_OWNING int *p, CERASTES_OWNING int *q)
CERASTES_ENSURES(r, r == 0 || cerastes_owns(*r))
{
    return q;
}
