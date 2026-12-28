// expect: error postcondition @ L12
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pop_macro_system_redefinition.c
// Pins: question 2014: the twin of ../pop_macro_system_redefinition.c. `r == 2` is the value of the front end before the fork's 0045, which would verify it
#include <cerastes.h>
#include <sysfix_pop_macro.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return SYSFIX_POP_N;  // <- here
}
