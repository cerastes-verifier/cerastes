// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: Audit 1, issue 2: the operator's name comes from a system macro (`#define SYSFIX_ALIAS __has_include`) and its operand, the program's macro, from the #if line after it: the operand's record is a root of its own, recorded between the alias's and the operator's, so every record from the root to the operator counts. Refused at the place the record names (the #define of the program's macro when the system header evaluates the operator, the program's line when the program's text does), both modes; accepted before (the side session's container probe (f)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_alias.h
// Expectation from the side session's container probe (f) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define PROGHDR "lit_reject_has_include_sys_alias.c"  // <- here
#include <sysfix_has_alias.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_ALIASED)
{
  return SYSFIX_ALIASED;
}
