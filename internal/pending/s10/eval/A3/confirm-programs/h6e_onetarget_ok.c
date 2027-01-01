#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p)) { *h->p = 9; }
int main(void) { int x = 5; int y = 6; struct H h = {&x, 0}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 ? h.p == &x : h.p == &y)) CERASTES_DECREASES(3 - i)
  while (i < 3) { setH(&h); h.p = &y; i = i + 1; }
  return 0; }
