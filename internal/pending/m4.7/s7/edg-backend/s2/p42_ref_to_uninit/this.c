#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_REF_TO_UNINIT int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));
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
    *p = 5;
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
