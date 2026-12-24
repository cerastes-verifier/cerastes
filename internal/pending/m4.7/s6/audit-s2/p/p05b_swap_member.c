#include <cerastes.h>
#include <stddef.h>
struct h { int *p; };
void set(struct h *h) CERASTES_REQUIRES(h != NULL && cerastes_owns(*h) && h->p != NULL && cerastes_owns(*h->p))
  CERASTES_ENSURES(cerastes_owns(*h) && h->p != NULL && cerastes_owns(*h->p));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    int x = 0;
    struct h h;
    h.p = &x;
    set(&h);
    int *q = where();
    *q = 3;
    *h.p = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
