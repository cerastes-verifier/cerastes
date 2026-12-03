#include <cerastes.h>

void f(int *p, int *q, int n) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, p < q ? n : 0)) CERASTES_ENSURES(cerastes_owns_range(p, p < q ? n : 0)) { (void)p; (void)q; (void)n; }
