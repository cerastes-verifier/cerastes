#include <cerastes.h>

CERASTES_PURE int pf2(int n) { return n; }
void f(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_live(p) && cerastes_live(q) && pf2((int)(q - p)) >= 0) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)p; (void)q; }
