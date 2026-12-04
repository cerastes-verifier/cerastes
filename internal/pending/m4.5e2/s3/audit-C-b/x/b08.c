#include <cerastes.h>
#include <stdlib.h>
void rel(int *b CERASTES_OWNING);
int cl(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 1; rel(m); p[1] = 2; return 1; }
