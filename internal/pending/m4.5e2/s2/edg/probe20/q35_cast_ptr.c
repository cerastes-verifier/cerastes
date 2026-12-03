#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && (char *)(p + 1) != 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; (void)n; }
