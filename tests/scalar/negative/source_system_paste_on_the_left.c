// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20; platform: linux
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (f) a system header's macro that pastes written text on the left of its parameter (glibc's `__GLIBC_USE(F)` is `__GLIBC_USE_ ## F`) is refused on a condition line also with one plain number: it forms a name. Here the three agree (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and Audit C (session 11, S1), before any run of this file on a build with the rule: one error at line 9.
#include <features.h>
#include <cerastes.h>

#if __GLIBC_USE(5)
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
