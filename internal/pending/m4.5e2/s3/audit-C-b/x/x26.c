#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
void f(int **pp, int *p, int n) CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp) && cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp) && cerastes_owns_range(p + 1, n)) { **pp = 1; p[1] = 2; }
int cl(void) { int x = 0; int *q = &x; int a[3] = {0, 0, 0}; f(&q, a, 2); return a[0]; }
