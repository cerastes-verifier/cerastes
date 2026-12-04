// audit C-a: decision 0040 item 2: a guarded difference (the row is under the guard) and a difference after an ordering of two const pointers
#include <cerastes.h>
int *unconst(const int *p, int c) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(p) && (c ? r - p == 0 : 1));
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { int *w = unconst(q, 1); return w == q; }
