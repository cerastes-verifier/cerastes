#include <cerastes.h>
#include <stddef.h>
struct one { int v; };
struct box { struct { int x; } w; int k; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->w.x));
struct one *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct one s; return &s; }
int use(void) { struct box *p = get(); struct one *q = where(); q->v = 3; p->w.x = 5; CERASTES_CHECK(q->v == 3); return 0; }
