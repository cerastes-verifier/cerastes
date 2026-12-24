#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int in; };
static struct pair s;
struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
static struct pair *where(void)
    CERASTES_REQUIRES(cerastes_owns(s))
    CERASTES_ENSURES(r, r == &s && cerastes_owns(s))
{
    return &s;
}
int use(void)
    CERASTES_REQUIRES(cerastes_owns(s))
    CERASTES_ENSURES(r, cerastes_owns(s))
{
    struct box *p = get();
    struct pair *q = where();
    q->b = 3;
    p->in = 5;
    CERASTES_CHECK(q->b == 3);
    return q->b;
}
