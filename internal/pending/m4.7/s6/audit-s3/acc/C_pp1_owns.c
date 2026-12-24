#include <cerastes.h>
#include <stddef.h>
int g1; int g2; struct pp { int *a; struct { int *b; } n; };
int * *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pp *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pp s;
    return &s;
}
void use(void)
{
    int * *r = get();
    struct pp *q = where();
    q->n.b = &g1;
    *r = &g2;
    CERASTES_CHECK(q->n.b == &g1);
}
