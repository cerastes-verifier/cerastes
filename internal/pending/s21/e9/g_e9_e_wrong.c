// E9 wrong: a counting function with an ensures, over the whole range
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int cnt(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, 0 <= r && r <= n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : cnt(a, n - 1) + (a[n - 1] == 0 ? 1 : 0);
}

void fill(int *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cnt(p, n) >= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}
