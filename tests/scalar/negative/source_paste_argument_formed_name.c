// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (f) a system header's pasting macro whose argument is a name, not one plain number: `UINT64_C(A_)` forms `A_UL`. Here the three agree (fail closed): the refusal does not rest on what the formed macro holds
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) as amended after Audit B (H1), before any run of this file on a build with the amended rule: one error at line 10.
#include <cerastes.h>
#include <stdint.h>

#define A_UL 1
#if UINT64_C(A_) - 98 > 0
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
