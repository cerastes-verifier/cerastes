#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
struct in *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r));
struct in *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r))
{ static struct in s; return &s; }
int use(void) { struct in *p = get(); struct in *q = where(); CERASTES_CHECK(p != q); return 0; }
