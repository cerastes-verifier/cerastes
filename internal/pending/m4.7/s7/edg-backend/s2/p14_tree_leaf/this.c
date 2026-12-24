#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct tree
{
    int v;
    CERASTES_OWNING struct tree *l;
    CERASTES_OWNING struct tree *r;
};
struct root
{
    CERASTES_OWNING struct tree *t;
};
void grow(struct root *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
void use(struct root *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
    int *q = where();
    grow(o);
    if (o->t != NULL)
    {
        *q = 3;
        o->t->v = 5;
        CERASTES_CHECK(*q == 3);
    }
}
