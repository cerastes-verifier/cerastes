#include <cerastes.h>
struct holder { int *q; };
struct holder f3(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_live(r.q)) { struct holder h = {p}; return h; }
struct holder f4(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*r.q)) { struct holder h = {p}; return h; }
int use(void) CERASTES_ENSURES(r, r == 6) { static int x; x = 5; struct holder h = f4(&x); *h.q = 6; return *h.q; }
