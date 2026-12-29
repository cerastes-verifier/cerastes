// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/range_loop_least_offset.c
// Pins: a false check in the loop's body, under a `requires` that makes the range non-empty: the loop's statement cuts no path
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
    CERASTES_REQUIRES(cerastes_reads_range(&p[1], n) && n > 2 && n < 1000)
{
  [[maybe_unused]] int a = p[2];
  int s = 0;
  int i = 0;
  keep_slot(&p[2]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && a == p[2]) CERASTES_DECREASES(n - i) while (i < n) {
    [[maybe_unused]] int v = p[1 + i];
    CERASTES_CHECK(n < 3); // <- here
    i++;
  }
  CERASTES_CHECK(a == p[2]);
  return s;
}
