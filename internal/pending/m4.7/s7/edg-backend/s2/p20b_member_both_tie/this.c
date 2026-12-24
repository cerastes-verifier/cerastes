#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct wrap
{
    int *p;
};
void refill(struct wrap *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_owns_block(o->p) && o->p == cerastes_old(o->p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(struct wrap *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_owns_block(o->p))
{
    int *q = where();
    refill(o);
    *q = 3;
    *o->p = 5;
    CERASTES_CHECK(*q == 3);
}
