#include <cerastes.h>
#include <stddef.h>
struct two { int *p; int *q; };
void refill(struct two *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p) && cerastes_owns_block(o->q))
    CERASTES_ENSURES(cerastes_owns(*o) && o->p == cerastes_old(o->q) && o->q == cerastes_old(o->p) && cerastes_owns_block(o->p) && cerastes_owns_block(o->q));
void user(struct two *o)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_owns_block(o->p) && cerastes_owns_block(o->q))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_owns_block(o->p) && cerastes_owns_block(o->q))
{
    refill(o);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
