#include <cerastes.h>
#include <stddef.h>
int g;
struct d { int &v; };
d *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
d *where() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static d s{g}; return &s; }
int use() { d *p = get(); d *q = where(); CERASTES_CHECK(p != q); return 0; }
