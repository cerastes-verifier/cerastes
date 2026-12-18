// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: the program's macro reaches a system header's operator through a system macro's parameter (`SYSFIX_HAS(PROGHDR)`): its record is a sibling of the operator's under the system macro. Refused at the place the record names (the #define of the program's macro when the system header evaluates the operator, the program's line when the program's text does), both modes; accepted before (the side session's container probe (b)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_param.h
// Expectation from the side session's container probe (b) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define PROGHDR "lit_reject_has_include_sys_param.c"  // <- here
#include <sysfix_has_param.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_PARAM)
{
  return SYSFIX_PARAM;
}
