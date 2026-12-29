// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/range_loop_least_struct.c
// Pins: M4.5e1f item 6, per leaf: after the keeping call the function holds less than it promises back: the loop holds the least share, and the error is at the `return`, whose `ensures` gives the range back (without item 6 the loop's entry fails first)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r <= n)
{
  int s = 0;
  int i = 0;
  keep_slot(&p[1].y);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i].x == p[i].y) {
      s++;
    }
    i++;
  }
  return s; // <- here
}
