// expect: error postcondition @ L12
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/pragma_operator_system_operand.c
// Pins: the same unit with the result claimed to be 2: the header's pragma operator is accepted, so the only error is the claim's, at the return
// Expectation written before the first run
#include <cerastes.h>
#include <sysfix_pragma_operand.h>
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- here
}
