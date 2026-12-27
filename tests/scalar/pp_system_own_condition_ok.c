// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: (c) and (d) question 1714: a system header's own `#if` and `#elif` lines that hold ordinary constants, a constant macro with a small number, or reach a list that holds a number from 2^63 as the number of a use of a known constant macro, do not refuse the program; (i) question 1715: nor does a system macro whose replacement list holds a character outside ASCII under an ASCII name (`SYSFIX_NA_OK`, which no condition reaches). The twin: negative/pp_system_own_condition_ok_wrong.c; the refused lines: negative/pp_system_own_condition_*.c
// Pre-registered from record 0011 item 4 (c) and (d) as amended by question 1714, before the build with the amended rule exists: verifies. The part about (i) is pre-registered from question 1715, before the build of that rule exists: verifies.
#include <cerastes.h>
#include <sysfix_own_condition.h>

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return SYSFIX_OWN_PLAIN + SYSFIX_OWN_USE + SYSFIX_OWN_LIST;
}
