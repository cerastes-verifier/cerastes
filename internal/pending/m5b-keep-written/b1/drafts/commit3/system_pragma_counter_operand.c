// expect: rejected cerastes-preprocessor_state_change @ L8
// expect: rejected cerastes-preprocessor_state_change @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: record 0084 C5: a system header's pragma operator whose operand expands `__COUNTER__`, a macro defined at no position: it is not a system file's, so the operator is refused, and so is the `__COUNTER__` that it holds. The driver's check of the annotated reading accepts this header: the events' gate alone refuses it
#include <cerastes.h>
#include <sysfix_pragma_counter.h>  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
