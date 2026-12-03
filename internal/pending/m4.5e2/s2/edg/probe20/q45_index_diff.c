#include <cerastes.h>

int f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && p == q && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[q - p]) { return p[0]; }
