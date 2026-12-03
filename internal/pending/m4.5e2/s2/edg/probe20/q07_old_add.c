#include <cerastes.h>

int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == cerastes_old(*(p + 1))) { return p[1]; }
