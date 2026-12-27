// expect: rejected cerastes-preprocessor_state_change @ L17
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: 0074 item 18: a system header that ends in `_Pragma(`, the string and `)` from the program: reported at the `#include`, where the back end's empty chain refuses it. Under the pragma GCC may run the iterations as if independent (`-O2`: 4 where 63 is claimed), so the contract holds only for the plain loop.
// Expectation from edg-backend-G2's rule (record 0074 item 18: operator and operand in one system header), written before the first run
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 63)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_open_tail.h>  // <- here
  "GCC ivdep")
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i++;
  }
  return a[i - 1];
}
