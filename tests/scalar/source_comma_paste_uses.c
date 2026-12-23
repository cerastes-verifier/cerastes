// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_comma_paste_* tests (a rejected twin does not count for the twin rule)
// Pins: (a) the uses of the GNU comma form that the three preprocessors read alike stay accepted: written in the program's own text, the variadic argument omitted with every named parameter given (`F(0)`, `N(0)`) or holding a token as written (`F(0, 7)`, `N(0, 7)`, and `F(0, E)` with an empty macro `E`, where all three keep the comma)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: verifies.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)
#define N(a, rest...) G(a, ## rest)
#define E

int f(void)
    CERASTES_ENSURES(r, r == 12122)
{
  return F(0) * 10000 + F(0, 7) * 1000 + N(0) * 100 + N(0, 7) * 10 + F(0, E);
}
