// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a STATED claim on a non-bare operand: `reads_range(a, 2)` shows that `a` itself is inside its object, but `a + 2` is the one-past-the-end address of a 2-element object and may be the start of the next one, so `r == (a + 2 == b)` is not stated: refused. With `x[2]` and `y[1]` the model says `same(&x[0], &y[0]) == 0` while C may say 1
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads(*b) && r == (a + 2 == b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[2] = {0, 0};
  char y[1] = {0};
  bool s = same(&x[0], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
