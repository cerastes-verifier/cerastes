// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20; platform: linux
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (f) a `#if` line that reaches a system header's macro that pastes two of its own parameters, `__CONCAT` of glibc's <sys/cdefs.h>: it forms `u'a'` from the program's pieces, unsigned for gcc and clang (SEEN is 1) and signed for the front end (SEEN is 0)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and its system macros that paste two of their own parameters (build c3b), before any run of this file with the rule: one error at line 9.
#include <sys/cdefs.h>
#include <cerastes.h>

#if __CONCAT(u, 'a') - 98 > 0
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
