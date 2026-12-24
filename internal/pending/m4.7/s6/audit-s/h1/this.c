#include <cerastes.h>
#include <stddef.h>

struct point
{
    int x;
    int y;
};

struct point *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct point *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct point s;
    return &s;
}

int use(void)
{
    struct point *p = get();
    struct point *q = where();
    q->y = 3;
    p->x = 5;
    CERASTES_CHECK(q->y == 3);
    return q->y;
}
