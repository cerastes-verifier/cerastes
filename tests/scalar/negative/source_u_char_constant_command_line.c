// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c23, c++20
// verify-options: "-DC=u'a'"
// twin: tests/scalar/source_plain_char_constant_in_if.c
// Pins: (c) a `u` constant in a macro of the command line, which every replacement list is read for: refused with no position
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c) as amended after Audit B (H1), before any run of this file on a build with the amended rule: one error with no position. It was registered at the `#if` line under the rule before Audit B, which read a command-line macro only where a condition reaches it.
#include <cerastes.h>

#ifndef C
#define C 0
#endif
#if C - 98 > 0
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
