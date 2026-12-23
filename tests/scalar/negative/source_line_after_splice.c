// expect: rejected cerastes-ambiguous_source_text @ L13
// mode: c23, c++20
// twin: tests/scalar/source_assert_over_lines.c
// Pins: (b) `__LINE__` after line splices: the front end gives the line where the logical line starts (11), gcc and clang the token's own line (13), so the `ensures` was proved of a program that returns another number
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (b) and M4.6 session 11's il-analyst report 3 (B), before the build with the rule exists: one error at line 13.
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 11)
{
  int m = \
\
__LINE__;
  return m;
}
