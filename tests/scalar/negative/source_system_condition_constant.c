// expect: rejected cerastes-ambiguous_source_text @ L6
// mode: c23, c++20; platform: linux
// twin: tests/scalar/source_system_condition_macro.c
// Pins: Audit B's H2: a macro of the program that a system header's own condition reads holds a `u` constant: the value of `_POSIX_C_SOURCE` differs, <limits.h> declares another set of macros, and `r == 2` was proved of a program that returns 1
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c) as amended after Audit B (H2), before any run of this file on a build with the amended rule: one error at line 6.
#define _POSIX_C_SOURCE (u'\0' - 1 < 0 ? 1 : 200809L)
#include <cerastes.h>

#include <limits.h>
#ifdef _POSIX2_LINE_MAX
#define V 1
#else
#define V 2
#endif
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
