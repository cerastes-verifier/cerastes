// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): an `owns(*p)` `char` cell written beside a literal (a same-field store with the whole permission, which is correct): verifies; the must-fail same-field store through a `reads` place prints an internal check beside its error, a listed limit, so it has no twin here
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  const char *s = "x";
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *p = 'z';
    c++;
    i++;
  }
  return s[0] + c;
}

int main(void)
{
  return 0;
}
