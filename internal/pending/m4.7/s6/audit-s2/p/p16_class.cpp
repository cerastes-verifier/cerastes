#include <cerastes.h>
#include <stddef.h>
struct d { int v; virtual int f() { return v; } };
d *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
d *where() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static d s; return &s; }
int use() { d *p = get(); d *q = where(); q->v = 3; p->v = 5; CERASTES_CHECK(q->v == 3); return 0; }
