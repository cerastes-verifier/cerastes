#include <cerastes.h>
#include <stddef.h>
struct four { int a; int b; int c; int d; };
struct box { int in[2]; int k; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
struct four *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct four s; return &s; }
int use(void)
{
    struct box *p = get();
    struct four *q = where();
    q->c = 3;
    p->in[1] = 5;
    CERASTES_CHECK(q->c == 3);
    return q->c;
}
