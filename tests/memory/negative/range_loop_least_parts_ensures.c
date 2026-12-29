// expect: error permission @ L36
// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/range_loop_least_parts.c
// Pins: M4.5e1f item 6, the array parts of a `reads` structure: after the keeping call the function holds less than it promises back: the loop holds the least share, and the error is at the `return`, whose `ensures` gives the structure back (without item 6 the loop's entry fails first)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int b[4];
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && 0 <= r && r <= 4)
{
  int t = 0;
  int i = 0;
  keep_slot(&s->a[1]);
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= t && t <= i) CERASTES_DECREASES(4 - i) while (i < 4) {
    if (s->a[i] == s->b[i]) {
      t++;
    }
    i++;
  }
  return t; // <- here
}
