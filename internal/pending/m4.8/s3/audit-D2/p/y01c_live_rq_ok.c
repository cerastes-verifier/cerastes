#include <cerastes.h>
struct holder { int *q; };
struct holder f3(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(r.q) && r.q == p) { struct holder h = {p}; return h; }
struct holder f4(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*r.q) && r.q == p && *r.q == 7) { *p = 7; struct holder h = {p}; return h; }
int use(void) CERASTES_ENSURES(r, r == 6) { int x = 5; struct holder h = f4(&x); int k = *h.q - 1; return k; }
