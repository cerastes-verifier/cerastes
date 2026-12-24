#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
typedef struct in *getter(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct in *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct in s; return &s; }
int use(getter *g) CERASTES_REQUIRES(g != NULL)
{ struct in *p = g(); struct in *q = where(); q->v = 3; p->v = 5; CERASTES_CHECK(q->v == 3); return 0; }
