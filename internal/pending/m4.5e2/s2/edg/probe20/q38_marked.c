#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && p + 1 <= p + n) { (void)p; (void)n; }
