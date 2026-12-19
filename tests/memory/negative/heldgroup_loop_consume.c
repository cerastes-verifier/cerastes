// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_callee_keeps.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), the back-edge rows of a parameter's held share: `take` does not return the share it is lent, so an iteration ends with less of p[0 .. n] than it began with: one permission error at the loop (the literal-free program prints the same)
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: permission at the marked line (the loop's closing brace)
// Correction after the first run (question 160): the first run reported the back-edge permission error at the closing brace of the loop body (L26), not at the `while` line the pre-registration named (the one-line loop of the probe x1 reports at its only line): expect line and marker moved to the brace; the verdict (permission, one error) is as pre-registered
#include <cerastes.h>
#include <stddef.h>

void take(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads_range(p, n + 1));

int f(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n + 1))
{
  const char *s = "x";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    take(p, n);
    c++;
    i++;
  }  // <- here
  return s[0] + c;
}

int main(void)
{
  return 0;
}
