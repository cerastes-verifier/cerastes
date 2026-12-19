// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_cell_alias_check.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), B-V: after the loop, where p may be the literal's first cell, *p == 'y' is false (the literal's value is 'x', and the loop's automatic value invariant for *p keeps it): the one `check` error, no internal check; a loop whose value snapshot dropped the literal's share would assume more than it held
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: check at the marked line (the value of the aliased cell is the literal's)
#include <cerastes.h>
#include <stddef.h>

int f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *s = "x";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c += (*p != 0) ? 1 : 1;
    i++;
  }
  if (p == s) {
    CERASTES_CHECK(*p == 'y');  // <- here
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
