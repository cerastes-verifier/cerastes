#include <cerastes.h>
#include <stddef.h>
unsigned *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static int s; return &s; }
int use(void) { unsigned *p = get(); int *q = where(); *q = 1; *p = 0; return *q; }
