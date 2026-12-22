// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: "-DS=\"é\"" "-DC=L'é'"
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (4) a character outside ASCII inside a character or string literal of a `-D` value is read as the compilers read it and stays accepted
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and session 11's probe (edg-backend-679, pr2), before the build with the rule exists: verifies.
#include <cerastes.h>

#ifndef C
// a native compile gets no -D
#define SEEN 1
#elif C == 0xE9
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
