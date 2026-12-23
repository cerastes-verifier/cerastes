// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_computed_include_quoted.c
// Pins: (g) a computed `#include` whose operand is a function-like macro that pastes a name together: the operand must be one object-like macro that is exactly one plain string. With `<a.h >` for the string the three include different files; here they agree (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) as amended after Audit B (H3), before any run of this file on a build with the amended rule: one error at line 10.
#include <cerastes.h>

#define CAT(a, b) a##b
#define HDR "../headers/source_computed_include.h"
#include CAT(HD, R)
#include "../headers/source_computed_include.h"
#define V FROM_HEADER

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
