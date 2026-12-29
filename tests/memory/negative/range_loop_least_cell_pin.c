// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/range_loop_least_while.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (b): two atoms of one field, here a read range and one `reads` cell): the program is CORRECT and is refused. Two atoms of the field: the loop keeps the first slot's share. With the least share there, Silicon's time on WRONG programs of such a shape is so long that their error comes late or not at all (table T-P)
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

int f(const int *p, const int *x, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000 && cerastes_reads(*x))
{
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (p[i] == *x) {
      s++;
    }
    i++;
  }
  return s;
}
