// audit C-a: decision 0040 item 2: the equality itself (the reference: rejected)
#include <cerastes.h>
int *unconst(const int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && r == p);
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q); return w == q; }
