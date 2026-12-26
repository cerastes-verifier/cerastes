// expect: rejected cerastes-preprocessor_state_change @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/pragma_operator_system_operand.c
// Pins: 0074 item 18: an operator event is accepted only when its chain of macros is not empty. A system header's `_Pragma` outside every macro is refused at the `#include`; what such an operator reads as its operand is in no chain, so nothing shows that the program had no part in it. The twin's header runs its operator through a macro
// Expectation from record 0074 item 18 (rule 2, as settled on 2026-12-26), written before the first run
#include <cerastes.h>
#include <sysfix_pragma_bare.h>  // <- here
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
