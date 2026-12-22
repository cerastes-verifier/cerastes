// expect: rejected cerastes-ambiguous_source_text @ L12
// mode: c23, c++20
// twin: tests/scalar/source_defined_grouped.c
// Pins: (h) the call opened by one replacement list and closed by another, the `#if` line itself free of parentheses: only the lists' own parentheses show it (gcc and clang V is 2, the front end 1)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit D (session 11, S1), before any run of this file on a build with the rule: one error, at the `#if` line.
#include <cerastes.h>

#define FOO BAR
#define E(x) x
#define OPEN E(
#define C OPEN defined FOO )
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
