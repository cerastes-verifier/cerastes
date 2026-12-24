#include <cerastes.h>
#include <stddef.h>
extern "C" {
struct in { int v; };
struct in *get(void) CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
struct in *where(void) CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static struct in s; return &s; }
}
int use() { in *p = get(); in *q = where(); q->v = 3; p->v = 5; CERASTES_CHECK(q->v == 3); return 0; }
