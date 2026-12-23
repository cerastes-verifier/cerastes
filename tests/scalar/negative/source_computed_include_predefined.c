// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_computed_include_quoted.c
// Pins: (g) the operand is a predefined macro, in a skipped group: `__FILE__` is a string, but not one the program wrote
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) and Audit C (session 11, S1), before any run of this file on a build with the rule: one error at line 9.
#include <cerastes.h>

#if 0
#include __FILE__
#endif
#define V 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
