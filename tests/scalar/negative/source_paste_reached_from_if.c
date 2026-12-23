// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (f) a `#if` line that reaches a macro of the program that pastes: the paste forms `u'a'`, unsigned for gcc and clang (SEEN is 1) and signed for the front end (SEEN is 0)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and the record's (f), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#define CAT(a, b) a##b
#if CAT(u, 'a') - 98 > 0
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
