// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: a system header's own pragma operator, its operand built by macros of the header (libc++'s form), is accepted: the positive beside negative/pragma_operator_system_operand_program_macro.c, without its `#define`. The fixture header is scripts/testdata/system_fixture/include/sysfix_pragma_operand.h
// Expectation from record 0074 item 18, the amendment "what the front end itself reports", written before the first run
#include <cerastes.h>
#include <sysfix_pragma_operand.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
