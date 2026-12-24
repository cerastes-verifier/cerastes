#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
inline int *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *p = (int *)calloc(1, sizeof(int));
    return p;
}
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
    int *p = get();
    *q = 3;
    if (p != NULL)
    {
        *p = 5;
        CERASTES_CHECK(*q == 3);
    }
    return p;
}
