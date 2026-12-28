// expect: rejected cerastes-preprocessor_state_change @ L16
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_operator_loop.c
// Pins: 0074 item 18, rule 2, and 0084 C5 as amended: the header ends in `_Pragma` and an empty macro, and the program writes the operand behind the `#include`. The event's chain holds the empty macro only. GCC 16 runs the program's pragma
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 63)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_outside_empty.h>  // <- here
  ("GCC ivdep")
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i = i + 1;
  }
  return a[63];
}
