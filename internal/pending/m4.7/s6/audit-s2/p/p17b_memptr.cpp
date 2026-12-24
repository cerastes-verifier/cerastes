#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
typedef int in::*mp;
mp *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
mp *where() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static mp s; return &s; }
int use() { mp *p = get(); mp *q = where(); CERASTES_CHECK(p != q); return 0; }
