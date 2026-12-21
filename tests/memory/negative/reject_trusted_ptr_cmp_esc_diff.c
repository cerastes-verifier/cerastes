// expect: error pointer-comparison @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): (the advisor's escape, probed on frozen/base, session 9: it is refused already, before the new rule; this pins the combined outcome, which the new rule must not change) equality through the difference of two pointers: `a - b == 0` keeps its own one-object row in an annotation (record 0065 item 7, `pointer-comparison`), reported as an error at the `ensures`; it is not a pointer comparison of the rule and gives no equality for two distinct objects
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: error pointer-comparison at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, r == (a - b == 0));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
