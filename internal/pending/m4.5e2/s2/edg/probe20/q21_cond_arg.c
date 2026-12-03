#include <cerastes.h>

CERASTES_PURE int pf(const int *a, int n) { return n; }
int f(int *p, int n, int c) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && pf(c ? p + 1 : p, n) == n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { return 0; }
