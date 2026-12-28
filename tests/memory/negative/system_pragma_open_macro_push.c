// expect: rejected cerastes-preprocessor_state_change @ L16
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_operator_loop.c
// Pins: 0074 item 18, rule 2: the header leaves open a `push_macro`, and the program names the macro
#include <cerastes.h>

int ramp(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, r == 63)
{
  int a[64] = {0};
  int i = 1;
  CERASTES_INVARIANT(k == 1 && 1 <= i && i <= 64 && a[i - 1] == i - 1)
  CERASTES_DECREASES(64 - i)
#include <sysfix_pragma_open_macro_push.h>  // <- here
"N")))
  while (i < 64) {
    a[i] = a[i - k] + 1;
    i = i + 1;
  }
  return a[63];
}
