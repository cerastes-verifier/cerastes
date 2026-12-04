#include <cerastes.h>
#include <stdlib.h>
void fa(int *b CERASTES_OWNING, int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { free(b); p[1] = 0; }
