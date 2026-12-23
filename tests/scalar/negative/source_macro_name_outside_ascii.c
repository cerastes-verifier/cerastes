// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/annotations/source_macro_for_name_outside_ascii.c
// Pins: (i) a macro whose name holds a character outside ASCII: `HASé` is defined, so gcc and clang take `defined(HASé)` for true (V is 1), the front end for false (V is 2), and `r == 2` was proved
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (i) and Audit D (session 11, B2 and the line beside it), before any run of this file on a build with the rule: one error, at the `#define`.
#include <cerastes.h>

#define HASé 5
#if defined(HASé)
#define V 1
#else
#define V 2
#endif
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
