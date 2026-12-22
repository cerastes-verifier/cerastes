// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (4)(b)(c) a raw string literal with a blank after a literal, and one with a delimiter of 16 characters, stay accepted
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and M4.6 session 11's il-analyst report 1 (H3, H4), before the build with the rule exists: verifies.
#include <cerastes.h>

#if 0
"a" R"(b)"
'a' R"x(c)x"
R"0123456789abcdef(d)0123456789abcdef"
R"(e)" "f"
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
