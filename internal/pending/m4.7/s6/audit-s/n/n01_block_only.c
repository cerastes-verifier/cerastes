#include <cerastes.h>
#include <stddef.h>
struct A { int v; };
struct B { long w; };
struct B *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    struct B *p = get();
    struct A *q = where();
    q->v = 3;
    CERASTES_CHECK(q->v == 3);
    return p == NULL;
}
