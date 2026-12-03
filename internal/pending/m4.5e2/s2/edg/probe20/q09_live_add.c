#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(cerastes_live(p + 1)) CERASTES_ENSURES(cerastes_live(p)) { (void)p; (void)n; }
