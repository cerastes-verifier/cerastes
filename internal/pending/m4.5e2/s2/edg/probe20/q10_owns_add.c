#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(*(p + 1))) CERASTES_ENSURES(cerastes_owns(*(p + 1))) { (void)p; (void)n; }
