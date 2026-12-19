// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): an `owns_range` int parameter written in the loop beside a char literal (a store to a field the literal's group does not have): verifies; the twin with `reads_range` is negative/heldgroup_loop_range_int_write.c
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int f(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n + 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n + 1))
{
  const char *s = "x";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    c++;
    i++;
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
