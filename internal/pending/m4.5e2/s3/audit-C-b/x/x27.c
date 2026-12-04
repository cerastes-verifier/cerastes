#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
int gl; int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns(gl) && cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns(gl) && cerastes_owns_range(p + 1, n)) { gl = 1; p[1] = 2; return gl; }
int cl(void) CERASTES_REQUIRES(cerastes_owns(gl)) CERASTES_ENSURES(r, cerastes_owns(gl)) { int a[3] = {0, 0, 0}; return f(a, 2); }
