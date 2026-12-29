// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6 (record 0081): a callee kept part of slot 1's share before a loop over the range: the loop's entry holds the range at the least share it has
// Was tests/memory/negative/range_loop_after_keep_pin.c (M4.5e1f session 2's approved flip)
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

int count7(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) {
      s++;
    }
    i++;
  }
  return s;
}
