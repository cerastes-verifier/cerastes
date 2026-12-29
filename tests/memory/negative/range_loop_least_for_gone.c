// expect: error permission @ L41
// mode: c23, c++20
// twin: tests/memory/range_loop_least_for.c
// Pins: an element is given away whole (`take`) before the loop; the range is owned, which item 6 leaves as it was, so the loop's entry fails (the keeping call is on a `char` cell, which the range cannot alias: the failure is the element's)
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

// the same for a character cell, which no `int` range can alias
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

// takes its cell whole and gives back the liveness cell only
void take(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(int *p, int n, const char *c)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && n < 1000 && cerastes_reads(*c))
{
  [[maybe_unused]] int a = p[1];
  int s = 0;
  int i = 0;
  keep_char(c);
  take(&p[2]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i && a == p[1]) CERASTES_DECREASES(n - i) for (; i < n;) { // <- here
    if (p[i] == 7) {
      s++;
    }
    i++;
  }
  return s;
}
