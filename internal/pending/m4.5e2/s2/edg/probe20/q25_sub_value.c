#include <cerastes.h>

int *f(int *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= i && i <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p - i) { return p - i; }
