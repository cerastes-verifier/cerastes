// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (f) the operand of a `defined` is exempt: `#if defined PASTER` of a pasting macro stays accepted, also after another `defined`
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and Audit C (session 11, S1), before any run of this file on a build with the rule: verifies.
#include <cerastes.h>

#define PASTER(a, b) a##b
#if defined PASTER
#define FIRST 1
#endif
#if defined(NOPE) || defined(PASTER)
#define SECOND 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return FIRST + SECOND;
}
