// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (h) a `defined` whose parentheses only group stays accepted: `(defined(A) || defined(B)) && X > 3`, one after a call that has closed, and `!defined` in parentheses. A macro that stands for `(defined(X) && X > 3)` is here in a skipped group only, where gcc and clang do not evaluate it: live, both reject it with -Wextra -Werror (`-Wexpansion-to-defined`), so the live form is a case of scripts/test_run_tests.py
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit C (session 11, N1), before any run of this file on a build with the rule: verifies.
#include <cerastes.h>

#define A 1
#define X 5
#define E(x) x
#define HAS_X (defined(X) && X > 3)
#if 0
#if HAS_X
#endif
#endif
#if (defined(A) || defined(B)) && X > 3
#define FIRST 1
#endif
#if E(1) && defined A && (!defined(B))
#define SECOND 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return FIRST + SECOND;
}
