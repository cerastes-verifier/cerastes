// expect: rejected cerastes-ambiguous_source_text @ L15
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_uses.c
// Pins: (a) the same with a named variadic parameter, `rest...`
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: one error at line 15.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define N(a, rest...) G(a, ## rest)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return N(0, );
}
