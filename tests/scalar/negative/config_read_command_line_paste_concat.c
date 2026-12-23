// expect: rejected cerastes-config_macro_read @ none
// mode: c23, c++20; platform: linux
// verify-options: --cerastes_verify_selftest=system_fixture '-DSYSFIX_CFG=__CONCAT(__ED,G__)'
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A, B1 (p/c05_curses_pinned.c): the same with a pasting macro of a system header in the command-line body (`__CONCAT(__ED,G__)`, glibc's <sys/cdefs.h>): the formed name comes from the pieces `__ED` and `G__` of the body. `platform: linux`: the macro and its definition are glibc's
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c5 is not frozen yet): one error, `@ none`; UNSURE whether the build also reports a line. The test-mutator confirms or corrects it on the next frozen build (question 160).
#include <cerastes.h>
#include <sys/cdefs.h>
#include <sysfix_has_cfg.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_CFG_SEEN)
{
  return SYSFIX_CFG_SEEN;
}
