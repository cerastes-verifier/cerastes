// audit C-d item 5: the corrected caller, with what it may conclude (line 9 must fail: the member x is not known)
#include <cerastes.h>
struct P { int x; int y; };
void set_y(struct P *p, int i, int v) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].y == v) { p[i].y = v; }
int use_elem(struct P *q, int n) CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n && q[0].y == 4) CERASTES_ENSURES(r, cerastes_owns_range(q, n) && q[n - 1].y == 9 && q[0].y == 4)
{
  set_y(q, n - 1, 9);
  CERASTES_CHECK(q[n - 1].y == 9 && q[0].y == 4);
  CERASTES_CHECK(q[n - 1].x == 9); /*W*/
  return 0;
}
