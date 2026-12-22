// expect: verified
// expect: native-ok
// mode: c23
// c-only: <iso646.h> spells `not` and `and` as macros in C only; in C++ they are operators (source_defined_alternative_tokens.cpp)
// twin-exempt: the must-fail counterparts are the rejected source_defined_* tests (a rejected twin does not count for the twin rule)
// Pins: (h) the neighbour of the <iso646.h> limit: `not defined(A)` and `and defined(B)` with no parenthesis after the word stay accepted in C
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit D (session 11, item 3), before any run of this file on a build with the rule: verifies.
#include <iso646.h>
#include <cerastes.h>

#define A 1
#if not defined(NOPE) and defined(A)
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
