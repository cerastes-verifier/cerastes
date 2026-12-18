// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: a system header's macro around the operator (`SYSFIX_HAS_HEADER(x)`), invoked in the program's own #if: the evaluation is the program's, refused at that line, both modes; accepted before (the side session's container probe (e)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_wrapper.h
// Expectation from the side session's container probe (e) (refused at the program's #if on the side session's build), written before this test's first run
#include <cerastes.h>
#include <sysfix_has_wrapper.h>
#if SYSFIX_HAS_HEADER(<stddef.h>)  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
