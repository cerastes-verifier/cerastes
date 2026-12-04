#include <cerastes.h>
#include <stdlib.h>
void use(int *b CERASTES_OWNING, int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns_range(p + 1, n));
int cl(void) { int a[3] = {1, 2, 3}; int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 1; use(m, a, 2); return a[0]; }
