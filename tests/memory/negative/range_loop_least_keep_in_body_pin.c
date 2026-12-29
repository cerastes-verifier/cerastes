// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/range_loop_least_while.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; question 1911): a keeping call inside the loop's body keeps a share of a slot each iteration, so no one snapshot survives the back edge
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

int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == 7) {
      s++;
    }
    keep_slot(&p[1]);
    i++;
  } // <- here
  return s;
}
