// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: a system header's whole pragma operators, written with a macro for `_Pragma` (`SF_OP("...")`), are accepted: operator and operand stand in the header. The positive beside negative/system_pragma_macro_tail.c and its neighbours: the same loop without the pragma
// Expectation from edg-backend-G2's rule (record 0074 item 18), written before the first run
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 63)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_macro_whole.h>
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i++;
  }
  return a[i - 1];
}
