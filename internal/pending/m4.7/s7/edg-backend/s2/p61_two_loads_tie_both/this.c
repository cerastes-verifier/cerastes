#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct wrap
{
    int *q;
};

void get(struct wrap **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp) && cerastes_owns_block((*pp)->q))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp) && cerastes_owns_block((*pp)->q) && *pp == cerastes_old(*pp) && (*pp)->q == cerastes_old((*pp)->q));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
}
