// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): a loop over a parameter's range `reads_range(p, n + 1)` of int beside a string literal in the function: the loop's snapshot of p's liveness place subtracts the literal's group (before the fix an internal check)
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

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
    c += (p[i] != 0) ? 1 : 1;
    i++;
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
