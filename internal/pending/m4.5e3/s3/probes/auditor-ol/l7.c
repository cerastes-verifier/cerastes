#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; bool used; unsigned char c; };
CERASTES_PURE bool dbl(int v) CERASTES_REQUIRES(-1000 <= v && v <= 1000) { return v + v > -3000; }
CERASTES_PURE bool f(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y == cerastes_old(p[k].y) && (k + 1 >= m || p[k + 1].x == cerastes_old(p[k + 1].x)));
}
void g(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
