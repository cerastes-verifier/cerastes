#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

int *use(getter_t *g)
    CERASTES_REQUIRES(g != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
    int *q = where();
    int *p = g();
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
