#include <cerastes.h>

int *f(int *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == i + p) { return i + p; }
