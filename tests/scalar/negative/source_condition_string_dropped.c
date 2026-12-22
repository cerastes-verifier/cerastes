// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_strings_outside_conditions.c
// Pins: (j) a plain string literal on a `#if` line, dropped by a macro: refused beyond the need (all three take the branch), since a quote read two ways would hide a `defined` from part (h)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j), before any run of this file on a build with the rule: one error, at the `#if` line.
#include <cerastes.h>

#define SECOND(a, b) b
#if SECOND("x", 1)
#define V 1
#else
#define V 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
