#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
    int *q = where();
    get(p);
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
}
