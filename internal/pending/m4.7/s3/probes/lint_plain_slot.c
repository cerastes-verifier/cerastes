#include <cerastes.h>
#include <stddef.h>
int *slot(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && r != NULL && cerastes_owns(*r)) { static int s = 0; (void)p; return &s; }
int use(void) { int x = 1; int *q = slot(&x); *q = 2; return x; }
