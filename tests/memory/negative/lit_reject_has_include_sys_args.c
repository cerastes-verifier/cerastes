// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: Audit 1, issue 1: the system header's own operator takes its whole operand, parentheses included, from a system macro (`#if __has_include SYSFIX_ARGS`) that names the program's macro: the operator record's end lies in that macro's #define. Refused at the place the record names (the #define of the program's macro when the system header evaluates the operator, the program's line when the program's text does), both modes; accepted before (the side session's container probe (h)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_args.h
// Expectation from the side session's container probe (h) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define PROGHDR "lit_reject_has_include_sys_args.c"  // <- here
#include <sysfix_has_args.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_ARGS_SEEN)
{
  return SYSFIX_ARGS_SEEN;
}
