// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: question 2014 and the fork's 0045: a macro redefined without `#undef` between `push_macro` and `pop_macro` comes back with the pushed definition (g++ 16 and clang 21: 1; the front end before 0045 gave 2). The redefinition stands in the system fixture header `sysfix_pop_macro.h`, where the front end prints no warning. Twin: negative/pop_macro_system_redefinition_wrong.c; the front-end pin: annotations/warnings/pop_macro_redefined.c
#include <cerastes.h>
#include <sysfix_pop_macro.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_POP_N;
}
