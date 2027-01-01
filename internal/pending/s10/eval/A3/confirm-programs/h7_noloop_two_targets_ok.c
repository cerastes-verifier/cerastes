#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p)) { *h->p = 9; }
int f(int c) { int x = 5; int y = 6; struct H h = {&x, 0}; if (c > 0) { h.p = &y; } setH(&h); return 0; }
int main(void) { return f(1); }
