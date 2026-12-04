// audit C-d item 5: an element atom over a structure with 2 member(s); the call at line 7 passes index `n - 1`
#include <cerastes.h>
struct P { int x; int y; };
void set_y(struct P *p, int i, int v) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].y == v) { p[i].y = v; }
int use_elem(struct P *q, int n) CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  set_y(q, n - 1, 9);
  return 0;
}
