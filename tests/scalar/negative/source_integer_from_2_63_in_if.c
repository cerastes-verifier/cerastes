// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_largest_integer_in_if.c
// Pins: (d) a decimal constant from 2^63 without a `u` suffix on a `#if` line: `-1 < 9223372036854775808` is true for the front end (SEEN is 1) and false for gcc and clang (SEEN is 0), so `r == 1` was proved
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (d) and Audit A (session 11, N1), before any run of this file with the rule: one error at line 8.
#include <cerastes.h>

#if -1 < 9223372036854775808
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
