#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int k; struct { int in; } w; };
struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->w.in));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int use(void)
{
    struct box *p = get();
    struct pair *q = where();
    int *a = &q->b;
    int *b = &p->w.in;
    *a = 3;
    *b = 5;
    CERASTES_CHECK(*a == 3);
    return *a;
}
