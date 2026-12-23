// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the must-fail counterparts are the rejected source_defined_* tests (a rejected twin does not count for the twin rule)
// Pins: (h) in C++ `not`, `and` and `or` are operators, not names: a parenthesis that follows one of them groups, so a `defined` in it stays accepted
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and the rule as built (c3d), before any run of this file: verifies.
#include <cerastes.h>

#define A 1
#if not (defined(NOPE)) and (defined(A) or (defined B))
#define SEEN 1
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
