// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_largest_integer_in_if.c
// Pins: the listed limit of (d): an integer constant above 2^64 - 1 in a macro that no condition reaches is refused too (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (d) as amended after Audit B (H1), before any run of this file on a build with the amended rule: one error at line 8.
#include <cerastes.h>

#define TOO_BIG 18446744073709551616
#define SEEN 1

#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
