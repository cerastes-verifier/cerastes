// expect: rejected cerastes-ambiguous_source_text @ L7
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/source_system_condition_macro.c
// Pins: (f) a macro of the program that pastes and that a system header's condition expands: it forms `u'a'`, so the branch is taken by gcc and clang (1) and not by the front end (0)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and Audit C (session 11, S1), before any run of this file on a build with the rule: one error at line 7.
#define SYSFIX_CFG (u ## 'a' - 98 > 0)
#include <cerastes.h>
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SYSFIX_CFG_SEEN;
}
