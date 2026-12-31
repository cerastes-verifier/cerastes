#include <cerastes.h>
struct holder { int *q; };
struct holder f4(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*r.q) && r.q == p && *r.q == 7) { *p = 8; struct holder h = {p}; return h; }
struct holder f5(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(r, cerastes_owns(*r.q)) { struct holder h = {p}; return h; }
