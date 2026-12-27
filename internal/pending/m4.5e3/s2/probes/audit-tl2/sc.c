#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool pos(int i, const int *p, int n) { return !(0 <= i && i < n) || p[i] > 0; }
int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n - 1) && 2 <= n && cerastes_forall(pos, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n - 1) && 0 < r)
{ return p[1]; }
int f1(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && cerastes_forall(pos, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && 0 < r)
{ return p[1]; }
int g(int *p, int n, int k)
    CERASTES_REQUIRES(0 <= k && k < n && n < 1000 && cerastes_owns_range(p + k, n - k))
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n - k) && 0 <= r)
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - k && s == 0)
  CERASTES_DECREASES(n - k - i)
  while (i < n - k)
  { p[k + i] = 0; i = i + 1; }
  return s; }
int g1(int *p, int n, int k)
    CERASTES_REQUIRES(0 <= k && 0 <= n && k < 1000 && n < 1000 && cerastes_owns_range(p + k, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && 0 <= r)
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && s == 0)
  CERASTES_DECREASES(n - i)
  while (i < n)
  { p[k + i] = 0; i = i + 1; }
  return s; }
