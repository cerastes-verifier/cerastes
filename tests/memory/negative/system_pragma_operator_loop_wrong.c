// expect: error postcondition @ L21
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_operator_loop.c
// Pins: 0074 item 18: the twin of the accepted operator: the loop beside a system header's operator is encoded as it is written. `r == 2` is what a binary with `GCC ivdep` on the loop returns
#include <cerastes.h>

int ramp_library(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_operand.h>
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i = i + 1;
  }
  return a[63];  // <- here
}
