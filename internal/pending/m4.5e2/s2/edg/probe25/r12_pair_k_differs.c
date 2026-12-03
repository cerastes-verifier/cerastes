#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n, int k) CERASTES_REQUIRES(n > 2 && k > 0 && cerastes_owns_range(p + k, n)) CERASTES_ENSURES(cerastes_owns_range(p + k + 1, n)) { return 0; }
