#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && cerastes_owns_array(r, 1));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

int *use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
    int *q = where();
    int *p = get();
    *q = 3;
    p[0] = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
