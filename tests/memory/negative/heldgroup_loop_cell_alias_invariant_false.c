// expect: error invariant-entry @ L16
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_cell_alias_invariant.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), B-V: the same loop with the invariant `*p != 'x'` in the branch where p is the literal's first cell: false on entry (the literal's value is 'x'), so invariant-entry at the invariant line, one error
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: invariant-entry at the marked line
#include <cerastes.h>
#include <stddef.h>

int f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *s = "x";
  int i = 0;
  if (p == s) {
    CERASTES_INVARIANT(0 <= i && i <= n && *p != 'x')  // <- here
    CERASTES_DECREASES(n - i)
    while (i < n) {
      i += (*p != 0) ? 1 : 1;
    }
    CERASTES_CHECK(*p != 'x');
  }
  return s[0];
}

int main(void)
{
  return 0;
}
