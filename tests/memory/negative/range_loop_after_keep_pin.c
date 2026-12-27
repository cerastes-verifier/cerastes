// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/range_loop_search.c
// Pins: PIN until M4.5e1f session 2 (plan item 6): a callee kept part of slot 1's share before a loop over the range: the loop's entry holds the range at the first slot's share and fails
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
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
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (p[i] == 7) {
      s++;
    }
    i++;
  }
  return s;
}
