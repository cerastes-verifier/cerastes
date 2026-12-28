// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: rejected cerastes-preprocessor_state_change @ L9
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: record 0075 item 10 (l) beside record 0084 C5: the chain of a pragma operator's event holds the macros of its operand too. Here the operator stands in a system macro and its operand expands `__COUNTER__`, a macro defined at no position, so it is
// not a system file's: the operator is refused, and so is the `__COUNTER__` that it holds. The driver's check of the annotated reading accepts this header: the events' gate alone refuses it
#include <cerastes.h>
#include <sysfix_pragma_counter.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
