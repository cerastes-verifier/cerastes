#include <cerastes.h>
#include <stddef.h>
struct A { int v; int w; };
struct A *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    struct A *p = get();
    struct A *q = where();
    q->v = 3;
    CERASTES_CHECK(q->v == 3);
    return p == q;
}
