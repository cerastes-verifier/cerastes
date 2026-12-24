#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING int *g;
void refill(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
    int *q = where();
    refill();
    if (g != NULL)
    {
        *q = 3;
        *g = 5;
        CERASTES_CHECK(*q == 3);
    }
}
