#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
struct in *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct in *w1(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct in s; return &s; }
struct in *w2(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct in s; return &s; }
int use(void)
{
    struct in *p = get();
    struct in *q = w2();
    q->v = 3;
    p->v = 5;
    CERASTES_CHECK(q->v == 3);
    return q->v;
}
