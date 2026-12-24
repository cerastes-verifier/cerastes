#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void tick(void)
    CERASTES_ENSURES(1 == 1);
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    CERASTES_OWNING static int *t = NULL;
    int *q = where();
    tick();
    if (t != NULL)
    {
        *q = 3;
        *t = 5;
        CERASTES_CHECK(*q == 3);
    }
}
