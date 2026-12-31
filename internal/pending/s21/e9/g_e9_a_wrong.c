// E9 wrong: the filler's invariant applies allz over the whole range [0, n), not yet filled
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool allz(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{
  return n == 0 || (a[n - 1] == 0 && allz(a, n - 1));
}

void fill(int *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (allz(p, n) || i < n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}
