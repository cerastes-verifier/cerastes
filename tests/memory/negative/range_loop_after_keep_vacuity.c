// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/range_loop_after_keep.c
// Pins: a false check behind the loop of range_loop_after_keep.c, under a `requires` that makes the range non-empty: the loop's statement cuts no path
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
  CERASTES_CHECK(n < 2); // <- here
  return s;
}
