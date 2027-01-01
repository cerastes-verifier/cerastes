#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p) && *h->p == 9) { *h->p = 9; }
int main(void) { int x = 5; struct H h = {&x, 0}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && h.p == &x) CERASTES_DECREASES(3 - i)
  while (i < 3) { setH(&h); i = i + 1; }
  CERASTES_CHECK(x == 5);
  return 0; }
