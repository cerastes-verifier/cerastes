#include <cerastes.h>
#include <stddef.h>
int &get() CERASTES_ENSURES(r, cerastes_owns(r));
int &where() CERASTES_ENSURES(r, cerastes_owns(r)) { static int s; return s; }
int use() { int &p = get(); int &q = where(); q = 3; p = 5; CERASTES_CHECK(q == 3); return 0; }
