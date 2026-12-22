// expect: rejected cerastes-ambiguous_source_text @ L14
// mode: c23, c++20
// twin: tests/scalar/source_assert_over_lines.c
// Pins: (b) `__LINE__` in a macro call that spans lines: the front end gives the line of the closing `)` (15), gcc and clang the token's own line, so the `ensures` was proved of a program that returns another number
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (b) and M4.6 session 11's il-analyst report 3 (B, ln.c), before the build with the rule exists: one error at line 14.
#include <cerastes.h>

#define LINE_OF(x) (x)

int f(void)
    CERASTES_ENSURES(r, r == 15)
{
  return LINE_OF(
      __LINE__
  );
}
