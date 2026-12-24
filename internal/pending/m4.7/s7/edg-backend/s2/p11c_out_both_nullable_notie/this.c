#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out) && (*out == NULL || cerastes_owns_block(*out)))
    CERASTES_ENSURES(cerastes_owns(*out) && (*out == NULL || cerastes_owns_block(*out)));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

int *use(int *p0)
    CERASTES_REQUIRES(cerastes_owns_block(p0))
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
    int *p = p0;
    int *q = where();
    get(&p);
    if (p == NULL)
    {
        return p;
    }
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
