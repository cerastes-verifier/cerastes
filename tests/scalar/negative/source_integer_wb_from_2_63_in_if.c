// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23
// c-only: the `wb` suffix is C23
// twin: tests/scalar/source_largest_integer_in_if.c
// Pins: (d) 2^63 with the C23 suffix `wb`: `-1 < 9223372036854775808wb` is true for the front end (SEEN is 1) and false for gcc and clang (SEEN is 0)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (d) and its `wb`, `z` and `uz` suffixes, before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#if -1 < 9223372036854775808wb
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
