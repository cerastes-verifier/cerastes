// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6, a global array held by `reads(g)`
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
  CERASTES_CHECK(a == g[1]);
  return s;
}
