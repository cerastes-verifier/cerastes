// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), B-V (the snapshots of the cell's value and flag places subtract the literal's cells): `reads(*p)` on a char beside the literal; after the loop, in the branch where p may be the literal's first cell, *p == 'x' holds (the literal's value is known through the cell the loop carried); the twin with 'y' is negative/heldgroup_loop_cell_alias_check_wrong.c
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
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
    CERASTES_CHECK(*p == 'x');
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
