// audit C-a item 2: a contract that states the negation over two members; the caller concludes from it
#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; }; struct G gs; int gm[2][3];
int both(int *p, int *q) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && !(p < q) && !(q < p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q)) { return *p + *q; }
int caller(void) { struct G s = {1, 2}; return both(&s.x, &s.y); }
