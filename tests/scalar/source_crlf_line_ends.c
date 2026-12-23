// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (3) CR LF line ends are read alike by all and stay accepted (a block comment over two lines, a skipped group, a line splice). The code lines of this file end in CR LF: `.gitattributes` keeps them (`-text`), and scripts/test_run_tests.py checks the bytes
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and A3's cr2_nomacro.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: verifies.
#include <cerastes.h>

/* a comment with CR LF line ends
   over two lines */
#if 0
1'0 /* closed */
#endif
#define SEEN \
  1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
