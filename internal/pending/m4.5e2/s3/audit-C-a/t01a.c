// audit C-a: decision 0040 item 2 through the new forms: an ORDERING of pointers whose pointees differ in qualifiers in a bodiless contract (p <= r && r <= p is r == p): must be rejected as r == p is
#include <cerastes.h>
int *unconst(const int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && p <= r && r <= p);
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q); return w == q; }
