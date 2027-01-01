#include <cerastes.h>
struct H { int *p; int k; };
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p)) { *h->p = 9; }
void k(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h)) CERASTES_ENSURES(cerastes_owns(*h)) { setH(h); }
