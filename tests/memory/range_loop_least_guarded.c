// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6, a guarded range atom (`n == 0 || reads_range(p, n)`): the statement and the snapshot stand under the guard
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
    CERASTES_REQUIRES((n == 0 || cerastes_reads_range(p, n)) && n > 2 && n < 1000)
{
  [[maybe_unused]] int a = p[1];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && a == p[1]) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) {
      s++;
    }
    CERASTES_CHECK(a == p[1]);
    i++;
  }
  CERASTES_CHECK(a == p[1]);
  return s;
}
