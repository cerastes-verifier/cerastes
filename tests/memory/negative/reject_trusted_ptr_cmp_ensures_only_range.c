// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): item (4) with range atoms: `reads_range(a, 1) && reads_range(b, 1)` in the `ensures` only beside `r == (a == b)`: an earlier rule refuses the atom (`unsupported_annotation`, decision 0060 item 1: a range nothing was taken for), so the new rule is never reached; pins the combined outcome (the line is the atom's)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_annotation at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 1) && cerastes_reads_range(b, 1) && r == (a == b));  // <- here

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
