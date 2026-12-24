#include <cerastes.h>
#include <stddef.h>
struct A { int v; int w; };
struct W { long k; struct A in; };
struct W *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    struct W *p = get();
    struct A *q = where();
    q->w = 3;
    p->in.v = 5;
    CERASTES_CHECK(q->w == 3);
    return 0;
}
