#include <cerastes.h>
int *get(CERASTES_OWNING int *p, CERASTES_OWNING int *q)
CERASTES_REQUIRES(p != 0 && q != 0)
CERASTES_ENSURES(r, (r == p || r == q) && cerastes_owns(*r))
{
    return *p < *q ? p : q;
}
