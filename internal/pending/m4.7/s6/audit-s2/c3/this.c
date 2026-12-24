#include <cerastes.h>
#include <stddef.h>
struct out { struct { int v; } in; };
struct box { struct out o; int k; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->o.in.v));
struct out *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static struct out s; return &s; }
int use(void) { struct box *p = get(); struct out *q = where(); q->in.v = 3; p->o.in.v = 5; CERASTES_CHECK(q->in.v == 3); return 0; }
