// expect: rejected cerastes-config_macro_read @ none
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture '-DSYSFIX_CFG=__ED ## G__'
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A, B1: a macro of the command line whose body FORMS a listed name by `##` (`__ED ## G__`) and that a system header's own `#if` reads by value (the fixture header `sysfix_has_cfg.h` is the stand-in for ncurses's `NCURSES_WIDECHAR`: the auditor's p/c03_curses.c; <curses.h> is not installed by scripts/ci-linux.sh, so the fixture is the CI-safe form). The name is formed in a command-line body, which no line of any file wrote: refused with no position
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c5 is not frozen yet): one error, `@ none` (the formed name supplied by a command-line body); UNSURE whether the build also reports a line. The test-mutator confirms or corrects it on the next frozen build (question 160).
#include <cerastes.h>
#include <sysfix_has_cfg.h>
int f(void)
    CERASTES_ENSURES(r, r == SYSFIX_CFG_SEEN)
{
  return SYSFIX_CFG_SEEN;
}
