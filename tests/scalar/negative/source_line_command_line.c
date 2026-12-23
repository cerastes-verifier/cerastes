// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c23, c++20
// verify-options: "-DLN=__LINE__"
// twin: tests/scalar/source_assert_over_lines.c
// Pins: (b) `__LINE__` in a macro of the command line, used or not: refused with no position
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (b), before any run of this file with the rule: one error with no position (the macro is defined on the command line).
#include <cerastes.h>

#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
