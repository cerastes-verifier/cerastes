// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), B-V: a user invariant that reads *p (`*p == 'x'`) in the branch where p is the literal's first cell holds on entry and is preserved: the loop's value snapshot of *p is the literal's value; the twin with `!=` is negative/heldgroup_loop_cell_alias_invariant_false.c
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const char *s = "x";
  int i = 0;
  if (p == s) {
    CERASTES_INVARIANT(0 <= i && i <= n && *p == 'x')
    CERASTES_DECREASES(n - i)
    while (i < n) {
      i += (*p != 0) ? 1 : 1;
    }
    CERASTES_CHECK(*p == 'x');
  }
  return s[0];
}

int main(void)
{
  return 0;
}
