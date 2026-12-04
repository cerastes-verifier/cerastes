#include <cerastes.h>
struct P { int x; int y; };
struct P *g1(struct P *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i && r == &p[i]) { (void)n; return p + i; }
struct P *g2(struct P *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i) { (void)n; return p + (i > 0 ? i - 1 : 0); } /* W L4 unless i == 0 */
