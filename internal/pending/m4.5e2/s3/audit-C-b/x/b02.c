#include <cerastes.h>
#include <stdlib.h>
void fa0(int *b CERASTES_OWNING, int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n)) { free(b); p[0] = 0; }
