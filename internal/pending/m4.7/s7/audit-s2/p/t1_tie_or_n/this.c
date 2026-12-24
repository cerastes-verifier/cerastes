#include <cerastes.h>
#include <stddef.h>
struct box { int n; int *p; };
void refill(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p))
    CERASTES_ENSURES(cerastes_owns(*o) && (o->n == 0 || o->p == cerastes_old(o->p)) && cerastes_owns_block(o->p));
void user(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_owns_block(o->p))
{
    refill(o);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
