// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (1) `#warning`, `#error` and `#pragma mark` lines whose comment closes on the line are read alike by all. In a skipped group: a verified test may not expect the warning that a live `#warning` prints (the live closed form is in scripts/test_run_tests.py)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and A3's w1b_warning.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: verifies.
#include <cerastes.h>

#if 0
#warning hello /* closed */
#error stop /* closed */
#pragma mark hello /* closed */
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
