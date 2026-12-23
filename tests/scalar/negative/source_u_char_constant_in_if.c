// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_plain_char_constant_in_if.c
// Pins: (c) a `u` character constant on a `#if` line: unsigned for gcc and clang (true, SEEN is 1), signed for the front end (false, SEEN is 0, so `r == 0` was proved)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c) and M4.6 session 11's il-analyst report 3 (C), before the build with the rule exists: one error at line 8.
#include <cerastes.h>

#if u'a' - 98 > 0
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
