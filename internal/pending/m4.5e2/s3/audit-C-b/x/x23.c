#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns(*r)) { static int s; (void)p; (void)n; return &s; }
