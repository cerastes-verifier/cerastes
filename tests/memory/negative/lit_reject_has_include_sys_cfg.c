// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/memory/lit_has_include_sys_own.c
// Pins: record 0075 item 10 (l), question 647: a configuration macro of the program (`SYSFIX_CFG`), tested in a system header's #if (record 0011 item 4 exempts that line), that forms `__has_include` by pasting: refused at the first record in the program's text (the invocation of `P` in SYSFIX_CFG's #define), both modes; accepted before (the side session's container probe (c)). The fixture header is scripts/testdata/system_fixture/include/sysfix_has_cfg.h
// Expectation from the side session's container probe (c) (refused at the same place on the side session's build), written before this test's first run
#include <cerastes.h>
#define P(x) __has_##x
#define SYSFIX_CFG P(include)("lit_reject_has_include_sys_cfg.c")  // <- here
#include <sysfix_has_cfg.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_CFG_SEEN)
{
  return SYSFIX_CFG_SEEN;
}
