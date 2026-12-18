// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: record 0075 item 10 (l), question 647: a system header's own evaluations stay accepted: written, through its own macro, with its own macro in the operand, and after a macro of the program that stands before the operator on the #if line (`#if PROGFLAG && __has_include(<stddef.h>)`: the operand is what lies after the operator's name, so the program's macro before it does not steer the file query); both modes, native-ok (the native compile gets the fixture directory as a system one). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_own.h; the must-fail neighbours are the lit_reject_has_include_sys_* pins
// Expectation from the side session's container probe (d) (accepted up to Silicon on the side session's build), written before this test's first run: verifies in both modes
#include <cerastes.h>
#define PROGFLAG 1
#include <sysfix_has_own.h>
int own(void)
    CERASTES_ENSURES(r, r == 2)
{
  return SYSFIX_OWN + SYSFIX_OWN_FLAG;
}
