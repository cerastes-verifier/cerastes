// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (e) `#pragma push_macro` and `pop_macro` with one plain string literal in parentheses are read alike and stay accepted
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) and the il-analyst's dm/pm1.c, before the build with the rule exists: verifies.
#include <cerastes.h>

#define N 1
#pragma push_macro("N")
#undef N
#define N 2
#pragma pop_macro("N")

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return N;
}
