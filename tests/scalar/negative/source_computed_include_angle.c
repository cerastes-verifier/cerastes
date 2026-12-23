// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_computed_include_quoted.c
// Pins: (g) a computed `#include` that reaches a macro whose replacement list holds a `<`: the three build the name from the tokens in different ways. With `<stddef.h>` they agree (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) and Audit A (session 11, B4), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#define HDR <stddef.h>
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
