// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_push_macro_plain_literal.c
// Pins: (e) an argument that is a macro, in a skipped group: clang expands it, the front end does not, so the argument must be one plain string literal wherever the pragma is written
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (e) and M4.6 session 11's il-analyst report 3 (E), before the build with the rule exists: one error at line 11.
#include <cerastes.h>

#define N 1
#define P "N"
#if 0
#pragma pop_macro(P)
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return N;
}
