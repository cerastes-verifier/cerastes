#include <cerastes.h>
#include <stdlib.h>
void fr(int *b, int *p, int n) CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p, n) && 1 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n)) { free(b); p[0] = 0; }
