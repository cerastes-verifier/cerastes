#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
struct box { struct in in[2]; int k; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
struct in *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct in s; return &s; }
int use(void)
{
    struct box *p = get();
    struct in *q = where();
    q->v = 3;
    p->in[0].v = 5;
    CERASTES_CHECK(q->v == 3);
    return q->v;
}
