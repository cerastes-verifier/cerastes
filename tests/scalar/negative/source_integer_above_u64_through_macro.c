// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_largest_integer_in_if.c
// Pins: (d) the same, hexadecimal, through a macro
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (d) and M4.6 session 11's il-analyst report 3 (D), before the build with the rule exists: one error at line 8.
#include <cerastes.h>

#define BIG 0x10000000000000000
#if BIG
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
