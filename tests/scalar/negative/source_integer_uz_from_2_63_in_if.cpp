// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c++20
// twin: tests/scalar/source_largest_integer_in_if.c
// Pins: (d) 2^63 with the suffix `uz`, refused with the others (here the three agree: fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (d) and its `wb`, `z` and `uz` suffixes, before any run of this file with the rule: one error at line 8.
#include <cerastes.h>

#if 9223372036854775808uz > 0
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
