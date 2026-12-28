#include <cerastes.h>
#include <stddef.h>
struct T { int a; int b; };
enum E { E0, E1 };
struct P { int x; int y; struct T t; int v[2]; struct P *nx; enum E e; };
CERASTES_PURE bool fn(int k, const struct P *p, int m, int r)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(((const struct P *)p)[k].y);
}
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(fn, p, n, 0))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
