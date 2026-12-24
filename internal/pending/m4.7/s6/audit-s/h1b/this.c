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
    int *a = &q->y;
    int *b = &p->x;
    *a = 3;
    *b = 5;
    CERASTES_CHECK(*a == 3);
    return *a;
}
