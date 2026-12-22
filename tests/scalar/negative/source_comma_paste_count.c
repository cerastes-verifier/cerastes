// expect: rejected cerastes-ambiguous_source_text @ L15
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_uses.c
// Pins: (a) a use of the GNU comma form with an empty variadic argument, `COUNT()`: the front end deletes the comma and the value is 1, gcc (both modes) and clang in C23 keep it and the value is 2, so `r == 1` was proved of a program that returns 2
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: one error at line 15.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define COUNT(...) G(0, ##__VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return COUNT();
}
