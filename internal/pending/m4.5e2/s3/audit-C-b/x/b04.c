#include <cerastes.h>
#include <stdlib.h>
int fd(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { int *m = (int *)malloc(sizeof(int)); int i = 0; if (m == NULL) { return 0; } *m = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[1 + i] = *m; i++; }
  free(m); return 1; }
