#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void *get(size_t n)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r, n));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

int *use(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *q = where();
    int *p = get(sizeof(int));
    if (p == NULL)
    {
        return NULL;
    }
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
