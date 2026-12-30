#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
CERASTES_LEMMA(void widen(int *p, int *q) CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(p <= q)
{
})
CERASTES_LEMMA(void same(int *p, int *q) CERASTES_REQUIRES(p <= q) CERASTES_ENSURES(p <= q)
{
})
long m0(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_GHOST(widen(p, q));
  return q - p; }
long m1(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_GHOST(same(p, q));
  return q - p; }
int main(void) { return 0; }
