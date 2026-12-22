// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (1) digit separators in a skipped group that no comment follows over a line's end are read alike by all and stay accepted: `1'000'000`, `1'0 /* closed */`, a `//` comment
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and A3's q07v_value.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: verifies.
#include <cerastes.h>

#if 0
1'000'000
1'0 /* closed */
// 1'0 /*
x = 1; // 1'0 /*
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
