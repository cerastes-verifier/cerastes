#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *g;
void refill(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns_block(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns_block(g) && g == cerastes_old(g));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns_block(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns_block(g))
{
    int *q = where();
    refill();
    *q = 3;
    *g = 5;
    CERASTES_CHECK(*q == 3);
}
