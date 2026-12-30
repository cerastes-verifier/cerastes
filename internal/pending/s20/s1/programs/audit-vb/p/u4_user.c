#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct C { char c; char d; };
struct X { int m[2][3]; int n; };
struct M { int m[3]; int n; };
struct P { int x; int y; };
// a user's invariant that speaks of the entry's values by a quantifier, beside the kept row
CERASTES_PURE bool y3(int k, const struct P *p, int n) { return !(0 <= k && k < n) || p[k].y == 3; }
int beside_user(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && cerastes_forall(y3, p, n) && p[1].y == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(y3, p, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(y3, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = p[i].y; i = i + 1; }
  return p[1].x == 3 ? p[1].y : p[1].y;
}
