// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_defined_grouped.c
// Pins: (h) the call written in a replacement list that the condition reaches: the error is at the `#if` line
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit C (session 11, N1), before any run of this file on a build with the rule: one error at line 11.
#include <cerastes.h>

#define FOO BAR
#define E(x) x
#define C E(defined FOO)
#if C
#define V 1
#else
#define V 2
#endif
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
