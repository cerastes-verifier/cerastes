// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: a macro of the program (`PROGHDR`) in the operand of a system header's own `#if __has_include(PROGHDR)`: the system header's branch, and so the value the program reads, would depend on whether the file the program names exists where cerastes runs (record 0011 item 4 exempts a system header's `#if` line, so nothing else refuses it). Refused at the place the record names (the #define of the program's macro when the system header evaluates the operator, the program's line when the program's text does), both modes; accepted before (the side session's container probe (a)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_operand.h
// Expectation from the side session's container probe (a) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define PROGHDR "lit_reject_has_include_sys_operand.c"  // <- here
#include <sysfix_has_operand.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_OPERAND)
{
  return SYSFIX_OPERAND;
}
