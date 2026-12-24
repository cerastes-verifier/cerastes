#include <cerastes.h>
#include <stddef.h>
struct box { int n; CERASTES_OWNING int *p; };
void refill(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && (o->n == 0 ? o->p == NULL : o->p == cerastes_old(o->p)));
void user(struct box *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
    refill(o);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
