#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
struct out { struct in in; };
struct in *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct out *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct out s; return &s; }
int use(void) { struct in *p = get(); struct out *q = where(); q->in.v = 3; p->v = 5; CERASTES_CHECK(q->in.v == 3); return 0; }
