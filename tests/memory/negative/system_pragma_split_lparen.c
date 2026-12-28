// expect: rejected cerastes-preprocessor_state_change @ L12
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/system_pragma_macro_operator.c
// Pins: record 0084 C5: a system header's pragma operator whose "(" the program writes: the operator and its macros are system files', the "(" is not. With C5 the events' gate refuses it, at the program's token; the driver's check of the annotated reading, which gave the same line before C5, refuses it too, so that the pin of C5 alone is EventsReaderTests in scripts/test_run_tests.py
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#include <sysfix_pragma_macro_tail.h>
  (  // <- here
#include <sysfix_pragma_macro_rest.h>
  return 1;
}
