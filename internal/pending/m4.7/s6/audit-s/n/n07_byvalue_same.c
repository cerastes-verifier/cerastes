#include <cerastes.h>
#include <stddef.h>
struct A { int v; int w; };
struct H { struct A *p; };
struct H get(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    struct H h = get();
    struct A *q = where();
    q->v = 3;
    h.p->v = 5;
    CERASTES_CHECK(q->v == 3);
    return 0;
}
