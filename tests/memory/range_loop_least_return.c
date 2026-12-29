// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6 costs nothing where nothing is kept yet: the loop stands before the keeping call and its `return` gives the whole range back (verifies on the base: a regression test)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

// the same for a character cell, which no `int` range can alias
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n, const char *y)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(*y) && n > 2 && n < 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) {
      return i;
    }
    CERASTES_CHECK(n > 2);
    i++;
  }
  keep_char(y);
  CERASTES_CHECK(n > 2);
  return n;
}
