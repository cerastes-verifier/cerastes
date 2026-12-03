#include <cerastes.h>

void f(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) {
  int *r = p;
  CERASTES_INVARIANT(p <= r && r <= q)
  CERASTES_DECREASES(q - r)
  while (r < q) { r++; }
}
