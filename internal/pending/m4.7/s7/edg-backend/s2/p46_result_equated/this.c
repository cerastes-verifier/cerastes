#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *get(int *p)
    CERASTES_ENSURES(r, r == p || cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(int *p)
{
    int *q = where();
    int *x = get(p);
}
