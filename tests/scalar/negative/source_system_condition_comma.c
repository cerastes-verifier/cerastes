// expect: rejected cerastes-ambiguous_source_text @ L10
// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/source_system_condition_macro.c
// Pins: (a) the GNU comma form used by a macro that a system header's condition expands: `COUNT()` is 1 for the front end (SEEN is 1), and 2 for gcc and for clang in C (SEEN is 0). Two refusals, at each of the two macros that the condition expands
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a) and Audit C (session 11, S1), before any run of this file on a build with the rule: an error at each of the lines 10 and 11.
#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define COUNT(...) G(0, ##__VA_ARGS__)
#define SYSFIX_CFG (COUNT() == 1)
#include <cerastes.h>
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_CFG_SEEN;
}
