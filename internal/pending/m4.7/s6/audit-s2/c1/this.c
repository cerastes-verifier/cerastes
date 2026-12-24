#include <cerastes.h>
#include <stddef.h>
struct in { int v; };
struct box { struct in in; int k; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(&r->in));
struct in *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r)) { static struct in s; return &s; }
int use(void) { struct box *p = get(); struct in *q = where(); struct in *a = &p->in; CERASTES_CHECK(a != q); return a != q; }
