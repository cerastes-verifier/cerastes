#include <cerastes.h>
#include <stddef.h>

struct A
{
    int v;
};

struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}

int api(struct A *a)
    CERASTES_REQUIRES(a != NULL && cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a))
{
    struct A *q = where();
    q->v = 3;
    a->v = 5;
    CERASTES_CHECK(q->v == 3);
    return q->v;
}
