#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_live(r));
struct one *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static struct one s; return &s; }
int use(void) { int *p = get(); struct one *q = where(); CERASTES_CHECK(p != &q->k); return 0; }
