// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_computed_include_quoted.c
// Pins: (g) the same, the `<` in a macro that the first one reaches
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) and Audit A (session 11, B4), before any run of this file with the rule: one error at line 10.
#include <cerastes.h>

#define ANGLE <stddef.h>
#define HDR ANGLE
#include HDR
#define SEEN 1

#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
