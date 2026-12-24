#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *p;
};

typedef void refill_t(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(struct box *o, refill_t *f)
    CERASTES_REQUIRES(cerastes_owns(*o) && f != NULL)
    CERASTES_ENSURES(cerastes_owns(*o))
{
    int *q = where();
    f(o);
    if (o->p != NULL)
    {
        *q = 3;
        *o->p = 5;
        CERASTES_CHECK(*q == 3);
    }
}
