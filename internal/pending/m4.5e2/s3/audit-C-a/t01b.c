// audit C-a: decision 0040 item 2 through the new forms: a DIFFERENCE of pointers whose pointees differ in qualifiers in a bodiless contract (r - p == 0)
#include <cerastes.h>
int *unconst(const int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && r - p == 0);
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q); return w == q; }
