// expect: error postcondition @ L13
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: the same unit with the result claimed to be 1 (the system header's own evaluations are accepted, so the error is the claim's, at the return), both modes
// Expectation written with the system fixture of record 0075 item 10 (l), question 647, before this test's first run: postcondition at the marked line
#include <cerastes.h>
#define PROGFLAG 1
#include <sysfix_has_own.h>
int own(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_OWN + SYSFIX_OWN_FLAG;  // <- here
}
