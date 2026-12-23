// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_computed_include_quoted.c
// Pins: (g) the operand is two tokens, the second an empty macro (here the three agree: fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) and Audit C (session 11, S1), before any run of this file on a build with the rule: one error at line 10.
#include <cerastes.h>

#define HDR "../headers/source_computed_include.h"
#define NOTHING
#include HDR NOTHING
#include "../headers/source_computed_include.h"
#define V FROM_HEADER

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
