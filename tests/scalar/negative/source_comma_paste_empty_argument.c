// expect: rejected cerastes-ambiguous_source_text @ L15
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_uses.c
// Pins: (a) the variadic argument there but empty, `F(0, )`: 1 for the front end, 2 for gcc and clang
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: one error at line 15.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return F(0, );
}
