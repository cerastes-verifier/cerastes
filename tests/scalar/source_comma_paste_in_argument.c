// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_comma_paste_* tests (a rejected twin does not count for the twin rule)
// Pins: (a) a use written in the argument of another macro (`assert`, and a macro of the program) stays accepted when its variadic argument is omitted or holds a token as written
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a) and the implementer's choice for a use in another macro's argument (as built), before any run of this file with the rule: verifies.
#include <assert.h>
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)
#define ID(x) (x)

int f(void)
    CERASTES_ENSURES(r, r == 12)
{
  assert(F(0) == 1);
  assert(F(0, 7) == 2);
  return ID(F(0)) * 10 + ID(F(0, 7));
}
