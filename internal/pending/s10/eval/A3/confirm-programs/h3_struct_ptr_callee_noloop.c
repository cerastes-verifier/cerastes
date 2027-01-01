#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p)) { *h->p = 9; }
int main(void) { int x = 5; struct H h = {&x, 0}; setH(&h); setH(&h);
  return 0; }
