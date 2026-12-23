// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (4c) a raw string that holds a backslash and a newline in its content stays accepted, in live text and in a skipped group, and so does one whose content holds `)x` before a splice that no quote follows, and a delimiter of basic characters
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B1 and B2), before any run of this file with the rule: verifies.
#include <cerastes.h>

#define DROP(x)
DROP(R"(a\
b)")
DROP(R"x(a)x\
y)x")
#if 0
R"xy_0(a \
b)xy_0"
#endif
#define SEEN 1
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
