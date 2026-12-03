#include <cerastes.h>

void f(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, q - p)) CERASTES_ENSURES(cerastes_owns_range(p, q - p)) { (void)p; (void)q; }
