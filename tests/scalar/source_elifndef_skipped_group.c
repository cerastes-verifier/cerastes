// expect: verified
// expect: native-ok
// mode: c23
// c-only: `#elifndef` is refused in C++20 (source_elifndef_skipped_group.cpp)
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (6) `#elifndef` is a directive of C23 that the front end, gcc and clang read alike, so the refusal is C++'s alone
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and M4.6 session 11's il-analyst report 2 (H5), before the build with the rule exists: verifies.
#include <cerastes.h>

#if 0
#elifndef NOT_DEFINED
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
