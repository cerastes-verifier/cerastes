#include <cerastes.h>
#include <stdlib.h>
int *mk(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) CERASTES_OWNING { int *m = (int *)malloc(sizeof(int)); (void)p; (void)n; if (m == NULL) { abort(); } *m = 0; return m; }
