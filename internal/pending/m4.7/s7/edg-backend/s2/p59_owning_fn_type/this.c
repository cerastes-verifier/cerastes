#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef CERASTES_OWNING int *getter_t(void);
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

int *use(getter_t *g)
    CERASTES_REQUIRES(g != NULL)
{
    int *q = where();
    int *p = g();
    return p;
}
