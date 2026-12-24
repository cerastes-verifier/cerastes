#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING int *get(void);
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

CERASTES_OWNING int *use(void)
{
    int *q = where();
    int *p = get();
    if (p == NULL)
    {
        return NULL;
    }
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
