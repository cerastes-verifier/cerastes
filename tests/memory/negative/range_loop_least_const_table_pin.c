// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/range_loop_least_while.c
// Pins: PIN, fail closed, home Part Q of record 0081, session 3 (internal/notes/m4.5e1f.md; record 0081 item 6's time rule, clause (a): a `const` table beside the range; read-only blocks are Part Q's): the program is CORRECT and is refused. The range may be the table, whose share the least would count, and the table's own place in the loop would then fail, so the loop keeps the first slot's share.
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

const int table[4] = {1, 2, 3, 4};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (p[i] == table[0]) {
      s++;
    }
    i++;
  }
  return s;
}
