#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p + r, n)) { return 0; }
