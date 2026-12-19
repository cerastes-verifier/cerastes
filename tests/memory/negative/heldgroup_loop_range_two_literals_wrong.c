// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_range_two_literals.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): an off-by-one check after the loop (c == n + 1; the invariant proves c == n), in the shape of its positive twin: the check fails at its line, one error
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int f(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_reads_range(p, n + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n + 1))
{
  const char *s = "x";
  const char *u = "yz";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c += (p[i] != 0) ? 1 : 1;
    i++;
  }
  CERASTES_CHECK(c == n + 1);  // <- here
  return s[0] + u[1] + c;
}

int main(void)
{
  return 0;
}
