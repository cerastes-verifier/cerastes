#include <cerastes.h>

int f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && q == p + 1 && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[q - p]) { return p[1]; }
