// expect: rejected cerastes-ambiguous_source_text @ L16
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_uses.c
// Pins: (a) a use inside another macro's expansion, fed an empty argument: `W()` is `F(0, )`, 1 for the front end, 2 for gcc and clang. The error is at the line of the use in the program
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: one error at line 16.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)
#define W(x) F(0, x)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return W();
}
