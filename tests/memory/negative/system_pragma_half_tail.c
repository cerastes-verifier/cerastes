// expect: rejected cerastes-preprocessor_state_change @ L18
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: 0074 item 18: a system header that ends inside the argument of a macro that makes the operator (`SF_DO2(GCC`), completed by the program's `ivdep)`. Clang and the front end run it; GCC refuses the program, so no compile of this shape with GCC says anything.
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
#include <sysfix_pragma_half_tail.h>
  ivdep)  // <- here
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i++;
  }
  return a[i - 1];
}
