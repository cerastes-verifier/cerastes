// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/range_loop_least_element.c
// Pins: a false check behind the loop, under a `requires` that makes the range non-empty: the loop's statement cuts no path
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

int f(const int *p, int k)
    CERASTES_REQUIRES(cerastes_reads(p[k]) && 0 <= k && k < 1000)
{
  [[maybe_unused]] int a = p[k];
  int s = 0;
  int i = 0;
  keep_slot(&p[k]);
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= i && 0 <= k && a == p[k]) CERASTES_DECREASES(3 - i) while (i < 3) {
    if (p[k] == 7) {
      s++;
    }
    CERASTES_CHECK(a == p[k]);
    i++;
  }
  CERASTES_CHECK(s < 3); // <- here
  return s;
}
