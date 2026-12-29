// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/range_loop_least_struct.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (d): three chunks, a structure of three `int` members): the program is CORRECT and is refused. A range over a structure of three `int` members is three chunks of one field, so the loop keeps the first slot's share. With the least share there, Silicon's time on WRONG programs of such a shape is so long that their error comes late or not at all (table T-P)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

struct Q {
  int x;
  int y;
  int z;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const struct Q *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  int s = 0;
  int i = 0;
  keep_slot(&p[1].y);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (p[i].x == p[i].y && p[i].z == 0) {
      s++;
    }
    i++;
  }
  return s;
}
