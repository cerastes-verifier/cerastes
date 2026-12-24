#include <cerastes.h>
#include <stddef.h>
struct A { int v; int x; };
CERASTES_OWNING struct A *make(void);
void drop(CERASTES_OWNING struct A *p);
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    CERASTES_OWNING struct A *b = make();
    if (b == NULL) { return 0; }
    struct A *q = where();
    q->v = 3;
    b->v = 5;
    CERASTES_CHECK(q->v == 3);
    drop(b);
    return 0;
}
