#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int **get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r) && *r != NULL && cerastes_owns_block(*r));
int **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int *s;
    return &s;
}
int *use(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int **q = where();
    int **w = get();
    int *x = *w;
    *q = NULL;
    if (x != NULL)
    {
        *x = 5;
        CERASTES_CHECK(*q == NULL);
    }
    return x;
}
