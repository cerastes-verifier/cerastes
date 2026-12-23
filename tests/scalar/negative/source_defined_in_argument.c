// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_defined_grouped.c
// Pins: (h) `defined NAME` in a macro's argument on a `#if` line: gcc and clang expand the argument first, so `defined FOO` asks for `BAR` (V is 2), the front end asks for `FOO` (V is 1), and `r == 1` was proved
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit C (session 11, N1), before any run of this file on a build with the rule: one error at line 10.
#include <cerastes.h>

#define FOO BAR
#define E(x) x
#if E(defined FOO)
#define V 1
#else
#define V 2
#endif
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
