#include <cerastes.h>
#include <stddef.h>
struct mix { char c; int k; };
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct mix *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static struct mix s; return &s; }
int use(void) { int *p = get(); struct mix *q = where(); q->c = 1; *p = 0; return q->c; }
