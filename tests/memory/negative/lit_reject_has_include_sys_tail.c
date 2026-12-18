// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647 (the auditor's re-read 2, issue 1): a system header that ends with the bare operator name (`__has_include`, included inside a `return` expression), its operand written as plain text in the program (no macro, so no record of the program's): the front end reads the operand across the header's end, and the operator record's end, the `)`, lies in the program's text. Refused there, both modes. The fixture header is scripts/testdata/system_fixture/include/sysfix_has_tail.h
// Expectation from the re-read's record dump (audit2/d1.c: the operator's end in the includer's line), written before this test's first run: refused at the operand's line
#include <cerastes.h>
int f(void)
{
  return
#include <sysfix_has_tail.h>
  ("lit_reject_has_include_sys_tail.c");  // <- here
}
