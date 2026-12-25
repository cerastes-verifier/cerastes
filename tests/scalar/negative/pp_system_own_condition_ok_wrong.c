// expect: error postcondition @ L14
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: the twin of pp_system_own_condition_ok.c: the claim 2 would need one of the three lines of the system header to take the other branch.
// Pre-registered from record 0011 item 4 (c) and (d) as amended by question 1714, before the build with the amended rule exists: one error, `postcondition`, at the marked line.
#include <cerastes.h>
#include <sysfix_own_condition.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return SYSFIX_OWN_PLAIN + SYSFIX_OWN_USE + SYSFIX_OWN_LIST;  // <- here
}
