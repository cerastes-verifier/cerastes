#include <cerastes.h>
#include <stddef.h>
struct box { int in[2]; };
struct box *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r->in));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r))
{ static int s; return &s; }
int use(void) { struct box *p = get(); int *q = where(); int *a = p->in; CERASTES_CHECK(a != q); return a != q; }
