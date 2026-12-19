// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_range_int.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), a strengthened postcondition (`r >= 121`, but the loop returns 'x' + n = 120 + n, which is 120 for n == 0): the loop's invariant and the literal's value are both used, so the postcondition fails at the return
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: postcondition at the marked line (the return)
// Correction after the first run (question 160): the first run was a front-end rejection (`c` is not in scope in the `ensures`): the strengthened postcondition is now `r >= 121` (the loop returns 120 + n); the verdict pre-registered (postcondition at the return) is unchanged
#include <cerastes.h>
#include <stddef.h>

int f(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n + 1) && r >= 121)
{
  const char *s = "x";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c += (p[i] != 0) ? 1 : 1;
    i++;
  }
  return s[0] + c;  // <- here
}

int main(void)
{
  return 0;
}
