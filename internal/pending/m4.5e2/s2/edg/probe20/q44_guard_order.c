#include <cerastes.h>

void f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q ? n > 0 : n == 0)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)p; (void)q; (void)n; }
