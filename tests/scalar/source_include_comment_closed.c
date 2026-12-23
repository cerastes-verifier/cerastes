// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (2) a comment that closes on an include line stays accepted, in live text and in a skipped group
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and A3's q02_skipped_include.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: verifies.
#include <cerastes.h>
#include <stddef.h> /* a comment that closes on its line */
#if 0
#include "a.h" /* and in a skipped group */ // and a line comment
#endif

#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
