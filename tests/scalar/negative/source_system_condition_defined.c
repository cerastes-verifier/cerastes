// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/source_system_condition_macro.c
// Pins: (h) a macro of the program that a system header's condition expands may reach no `defined` at all, also one whose parentheses only group, which a condition of the program may hold (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and the rule as built (c3d), before any run of this file: one error at line 10.
#define X 5
#include <cerastes.h>

#define SYSFIX_CFG (defined(X) && X > 3)
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_CFG_SEEN;
}
