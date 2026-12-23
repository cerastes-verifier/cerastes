// expect: rejected cerastes-config_macro_read @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A2's B1, the value form (no `defined`): the paste `a ## b` between `0'$'` and `'9'9` forms `__OPTIMIZE__`, which the `#if` then evaluates (c5 verified the program; gcc and clang -O2 take the branch, so `SEEN` is 1 where the verifier read 0). Refused at the `#if` line: route (b), and the expansion record of `__OPTIMIZE__` (route (c)) is rooted at the same line, so one error
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/d03_value.c), before any run on c6 (it is not frozen yet): one error at the `#if` line, by the first route that reaches the line (route (b)); c3 reported line 4 of the unshifted probe, the same line. The test-mutator confirms or corrects the line on c6 (question 160).
#include <cerastes.h>
#define DROP(x)
#define D(a, b) (DROP(0'$') a ## b DROP('9'9))
#if D(__OPTI, MIZE__)
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
