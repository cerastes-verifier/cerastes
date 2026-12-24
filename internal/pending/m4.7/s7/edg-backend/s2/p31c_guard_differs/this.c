#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
    get(q);
    free(q);
}
