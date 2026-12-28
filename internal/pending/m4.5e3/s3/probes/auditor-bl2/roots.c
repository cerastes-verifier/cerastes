#include <cerastes.h>
struct P { int x; int y; };
struct P ga[2];
CERASTES_PURE bool both(int k, const struct P *p, const struct P *q, int m, int c)
{
  return !(0 <= k && k < m) || (p[k].x == 0 && (c == 0 || q[k].x == 0));
}
CERASTES_PURE bool pair(int k, int j, const struct P *p, const struct P *q, int m, int c)
{
  return !(0 <= k && k < m && 0 <= j && j < m) || (p[k].x == 0 && (c == 0 || q[j].x == 0));
}
void f(struct P *p, int c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].x == 0 && c == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(both, p, ga, 1, c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[0].x = 7;
    i = i + 1;
  }
}
void g(struct P *p, int c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].x == 0 && c == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pair, p, ga, 1, c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[0].x = 7;
    i = i + 1;
  }
}
