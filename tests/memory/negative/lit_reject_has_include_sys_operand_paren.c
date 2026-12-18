// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: Audit 1, issue 1: the program's macro in the operand of a system header's own operator also supplies the `)`, so the operator record's end lies in the program's #define, before the operator: the operand is the run of records before the operator's whose roots lie after its name, with no bound from the end. Refused at the place the record names (the #define of the program's macro when the system header evaluates the operator, the program's line when the program's text does), both modes; accepted before (the side session's container probe (g)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_operand.h
// Expectation from the side session's container probe (g) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define PROGHDR "lit_reject_has_include_sys_operand_paren.c") || (0  // <- here
#include <sysfix_has_operand.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_OPERAND)
{
  return SYSFIX_OPERAND;
}
