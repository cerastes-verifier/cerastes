#include <cerastes.h>
#include <stddef.h>

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n, int g)
    CERASTES_REQUIRES((g == 0 || cerastes_reads_range(p, n)) && n > 2 && g == 1)
{
  int a = p[1];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && g == 1 && a == p[1]) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) {
      s++;
    }
    CERASTES_CHECK(a == p[1]);
    i++;
  }
  CERASTES_CHECK(a == p[1]);
  return s;
}
