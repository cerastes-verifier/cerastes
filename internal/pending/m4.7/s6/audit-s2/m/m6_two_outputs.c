#include <cerastes.h>
#include <stddef.h>
struct pt { int x; int y; };
struct w { struct pt *a; };
struct w get(void) CERASTES_ENSURES(r, r.a != NULL && cerastes_owns(*r.a));
struct pt *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static struct pt s; return &s; }
int use(void) { struct w p = get(); struct pt *q = where(); q->x = 1; p.a->x = 0; return q->x; }
