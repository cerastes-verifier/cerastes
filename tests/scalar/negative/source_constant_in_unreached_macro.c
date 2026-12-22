// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_plain_char_constant_in_if.c
// Pins: the listed limit of (c): a `u` character constant in the replacement list of a macro that no condition reaches is refused too (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c) as amended after Audit B (H1), before any run of this file on a build with the amended rule: one error at line 8.
#include <cerastes.h>

#define UNIT u'a'
#define SEEN 1

#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
