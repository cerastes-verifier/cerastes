// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_macro_* tests (a rejected twin does not count for the twin rule)
// Pins: (i) only the macro's own name and its parameters' names must be ASCII: a macro that stands for a name outside ASCII (`#define N größe`), also as a call's argument, stays accepted
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (i), before any run of this file on a build with the rule: verifies.
#include <cerastes.h>

#define N größe
#define TWICE(x) ((x) + (x))
#if defined(N)
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  int N = 3;
  return TWICE(größe) + SEEN;
}
