#include <cerastes.h>

int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r + 1 == p + 2) { return p + 1; }
