// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/pragma_operator_system_operand.c
// Pins: 0011 item 4, and record 0074 "What the chain does not cover" (Audit V, 2026-12-26): the program's `ignored` is expanded in the OPERAND of a system header's pragma operator. The chain of the front end's event stops before the operand, so the events' gate accepts it; this gate is what refuses the program. The reader's side of the limit is pinned by EventsReaderTests in scripts/test_run_tests.py
// Expectation from record 0011 item 4 and record 0074's amendment, written before the first run
#include <cerastes.h>
#define ignored once  // <- here
#include <sysfix_pragma_operand.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
