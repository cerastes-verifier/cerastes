// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/source_system_condition_macro.c
// Pins: (h) in a macro of the program that a system header's condition expands (the system fixture's `#if SYSFIX_CFG`): the front end takes the branch (1), gcc and clang do not (0)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit C (session 11, N1), before any run of this file on a build with the rule: one error at line 9.
#define FOO BAR
#define E(x) x
#define SYSFIX_CFG E(defined FOO)
#include <cerastes.h>
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_CFG_SEEN;
}
