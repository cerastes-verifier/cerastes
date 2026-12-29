// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6, nested loops: each loop has its own statement and snapshot
// Pre-registered from record 0081 item 6 before its first run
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
  [[maybe_unused]] int a = p[1];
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
