#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PREDICATE bool cell(int *p)
{
    return cerastes_owns_block(p);
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cell(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
    int *p = get();
}
