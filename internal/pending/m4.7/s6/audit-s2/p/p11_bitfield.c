#include <cerastes.h>
#include <stddef.h>
struct in { int v; int : 32; };
struct in *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct in *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct in s; return &s; }
int use(void) { struct in *p = get(); struct in *q = where(); q->v = 3; p->v = 5; CERASTES_CHECK(q->v == 3); return 0; }
