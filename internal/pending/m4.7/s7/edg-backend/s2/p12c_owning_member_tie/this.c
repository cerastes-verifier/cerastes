#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *p;
};

void refill(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && o->p == cerastes_old(o->p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
    int *q = where();
    refill(o);
    if (o->p != NULL)
    {
        *q = 3;
        *o->p = 5;
        CERASTES_CHECK(*q == 3);
    }
}
