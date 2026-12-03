#include <cerastes.h>

int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n) { return p; }
