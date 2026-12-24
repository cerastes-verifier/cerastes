#include <cerastes.h>
#include <stddef.h>

struct point
{
    int x;
    int y;
};

typedef struct point *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct point *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct point s;
    return &s;
}

int use(getter_t *g)
    CERASTES_REQUIRES(g != NULL)
{
    struct point *p = g();
    struct point *q = where();
    q->y = 3;
    p->x = 5;
    CERASTES_CHECK(q->y == 3);
    return q->y;
}
