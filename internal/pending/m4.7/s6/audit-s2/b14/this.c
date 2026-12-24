#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int in; int pad; };
struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int use(void) { struct box *p = get(); struct pair *q = where(); q->b = 3; p->in = 5; CERASTES_CHECK(q->b == 3); return 0; }
