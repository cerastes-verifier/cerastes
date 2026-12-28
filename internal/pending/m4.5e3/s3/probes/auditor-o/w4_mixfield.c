#include <cerastes.h>
struct P { int x; int y; };
// a scalar range and a structure range in one function: int cells of a, members of p: the entry read of p's leaf must not be taken for a's
CERASTES_PURE bool mix(int k, const struct P *p, const int *a, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(a[k]);
}
CERASTES_PURE bool mix2(int k, const struct P *p, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == cerastes_old(p[k].y);
}
CERASTES_PURE bool rest(int k, const struct P *p, int i, int m)
{
  return !(i <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}
void good(struct P *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(a, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(a, n) && cerastes_forall(mix2, p, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(rest, p, i, n) && cerastes_forall(mix2, p, a, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { a[i] = p[i].y; p[i].y = 0; i = i + 1; }
}
void bad(struct P *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(a, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(mix, p, a, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { a[i] = 1; p[i].y = a[i]; i = i + 1; }
}
