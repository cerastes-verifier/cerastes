// expect: rejected cerastes-preprocessor_state_change @ L16
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_operator_loop.c
// Pins: 0074 item 18, rule 2, and 0084 C5 as amended: a system header's pragma operator outside every macro is refused though a macro made its operand, so that its event's chain is not empty. GCC 16 at -O3 runs the header's `ivdep` on this loop and returns 2, clang 21 returns 63: `r == 63` must not verify
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 63)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_outside_stringized.h>  // <- here
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i = i + 1;
  }
  return a[63];
}
