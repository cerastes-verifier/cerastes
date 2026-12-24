#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void tick(void)
    CERASTES_ENSURES(1 == 1);
int **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    CERASTES_OWNING static int *t = NULL;
    tick();
    return &t;
}
