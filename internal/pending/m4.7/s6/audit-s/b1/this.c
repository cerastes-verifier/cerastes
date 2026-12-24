#include <cerastes.h>
#include <stddef.h>

struct A
{
    int v;
    int x;
};
struct B
{
    int v;
    int y;
};

struct B *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));

struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}

struct B *use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
    struct A *q = where();
    struct B *p = get();
    q->v = 3;
    p->v = 5;
    CERASTES_CHECK(q->v == 3);
    return p;
}
