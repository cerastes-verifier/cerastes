// expect: rejected cerastes-ambiguous_source_text @ L10
// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (c) and (f), Audit B's H1: `UINT64_C(A_)` pastes `A_` onto a suffix and forms `A_UL`, a macro of the program that the line does not name: `u'a'` there is unsigned for gcc and clang and signed for the front end, so `r == 2` was proved of a program that returns 1. Two refusals: the constant at its `#define`, the argument of the paste at the `#if` line
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c and f) as amended after Audit B (H1), before any run of this file on a build with the amended rule: an error at each of the lines 10 and 11.
#include <cerastes.h>
#include <stdint.h>

#define A_UL u'a'
#if UINT64_C(A_) - 98 > 0
#define V 1
#else
#define V 2
#endif
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
