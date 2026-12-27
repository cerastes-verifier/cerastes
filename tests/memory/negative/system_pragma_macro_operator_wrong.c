// expect: error postcondition @ L22
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: the same unit claiming 64: the header's operators are accepted, so the only error is the claim's, at the return
// Expectation written before the first run
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 64)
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
  return a[i - 1];  // <- here
}
