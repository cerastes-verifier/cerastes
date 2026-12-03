#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p + 1, n - 1)) CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1)) { (void)p; (void)n; }
