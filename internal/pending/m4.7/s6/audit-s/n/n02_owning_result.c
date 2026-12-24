#include <cerastes.h>
#include <stddef.h>
struct A { int v; };
struct B { long w; };
CERASTES_OWNING struct B *get(void)
    CERASTES_ENSURES(r, r != NULL);
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    struct A *q = where();
    q->v = 3;
    CERASTES_OWNING struct B *p = get();
    p->w = 5;
    CERASTES_CHECK(q->v == 3);
    return 0;
}
