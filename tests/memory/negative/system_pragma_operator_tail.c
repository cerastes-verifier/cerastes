// expect: rejected cerastes-preprocessor_state_change @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/pragma_operator_system_operand.c
// Pins: 0074 item 18: a system header that ends in a bare `_Pragma` takes the PROGRAM's `("...")` behind the `#include` as its operand, in GCC, clang and the front end. The program runs a pragma that the closed list of record 0017 refuses when written as `#pragma`, with no macro and no `_Pragma` in its own text; the empty chain is what refuses it
// Expectation from record 0074 item 18 (rule 2, as settled on 2026-12-26), written before the first run
#include <cerastes.h>
#include <sysfix_pragma_tail.h>  // <- here
("STDC FP_CONTRACT ON")
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
