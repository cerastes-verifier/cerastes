#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p)) { *h->p = 9; }
int f(struct H *g) CERASTES_REQUIRES(cerastes_owns(*g)) CERASTES_ENSURES(cerastes_owns(*g)) { int x = 5; int y = 6; struct H h = {&x, y}; h.p = g->p; setH(&h); return 0; }
int main(void) { int z = 1; struct H h = {&z, 0}; return f(&h); }
