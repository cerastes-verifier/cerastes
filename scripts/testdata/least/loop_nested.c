#include <cerastes.h>
#include <stddef.h>

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  int a = p[1];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && a == p[1]) CERASTES_DECREASES(n - i) while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && a == p[1]) CERASTES_DECREASES(n - j) while (j < n) {
      if (p[i] == p[j]) {
        CERASTES_CHECK(a == p[1]);
      }
      j++;
    }
    i++;
  }
  CERASTES_CHECK(a == p[1]);
  return s;
}
