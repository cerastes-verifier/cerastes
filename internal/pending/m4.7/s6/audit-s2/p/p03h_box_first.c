#include <cerastes.h>
#include <stddef.h>
struct box { int k; int in; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->k) && cerastes_owns(r->in));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    struct box *p = get();
    int *q = where();
    *q = 3;
    p->k = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
