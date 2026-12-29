// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/range_loop_least_while.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (b), question 1924: a read range beside an owned range of the same field that the loop writes): the program is CORRECT and is refused. With the least share there, Silicon's time on WRONG programs of such a shape is so long that their error comes late or not at all (table T-P)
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

int f(const int *p, int n, int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000 && cerastes_owns_range(q, m) && m > 2 && m < 1000)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m))
{
  [[maybe_unused]] int a = p[2];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && a == p[2]) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (i < m) {
      q[i] = p[i];
    }
    if (p[i] == 7) {
      s = 1;
    }
    i++;
  }
  CERASTES_CHECK(a == p[2]);
  return s;
}
