#include "h.h"
struct N { struct N *next; int v; };
CERASTES_PURE bool f1(int k, const struct N *p, int m) { return !(0 <= k && k < m) || p[k].next == NULL; }
void g(struct N *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ p[0].next = NULL; p[1].next = NULL; CERASTES_CHECK(cerastes_forall(f1, p, 2)); }
