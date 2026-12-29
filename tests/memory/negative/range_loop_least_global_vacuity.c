// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/range_loop_least_global.c
// Pins: a false check behind the loop, under a `requires` that makes the range non-empty: the loop's statement cuts no path
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

int g[4] = {1, 2, 3, 4};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(int k)
    CERASTES_REQUIRES(cerastes_reads(g) && k > 2)
{
  [[maybe_unused]] int a = g[1];
  int s = 0;
  int i = 0;
  keep_slot(&g[1]);
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= i && k > 2 && a == g[1]) CERASTES_DECREASES(4 - i) while (i < 4) {
    if (g[i] == k) {
      s++;
    }
    CERASTES_CHECK(a == g[1]);
    i++;
  }
  CERASTES_CHECK(k < 3); // <- here
  return s;
}
