// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/source_system_condition_macro.c
// Pins: (j) a string literal in a macro of the program that a system header's condition expands (the system fixture's `#if SYSFIX_CFG`): refused at its `#define`
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j), before any run of this file on a build with the rule: one error, at the `#define` of SYSFIX_CFG.
#define SECOND(a, b) b
#define SYSFIX_CFG SECOND("x", 1)
#include <cerastes.h>
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_CFG_SEEN;
}
