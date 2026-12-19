// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_owns_range_write.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): a store through a `reads_range` int parameter beside a char literal (a field the literal's group does not have): the store's permission row fails at the store, the one user error and no internal check
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: permission at the marked line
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
    p[i] = 0;  // <- here
    c++;
    i++;
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
