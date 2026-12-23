// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_strings_outside_conditions.c
// Pins: (j) a string literal in a replacement list of the program that a condition reaches, and on no condition's own line: the error is at the `#if` line
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j), before any run of this file on a build with the rule: one error, at the `#if` line.
#include <cerastes.h>

#define SECOND(a, b) b
#define DROPPED SECOND("x", 1)
#if DROPPED
#define V 1
#else
#define V 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
