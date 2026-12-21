// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): one operand stated only: `reads(*a)` shows `a` is not one past the end, but `b` is not stated (it may be the one-past-the-end address of the block before `a`'s), so `r == (a == b)` stays a VALUE occurrence: refused. With `a = &x[0]` and `b = &y[1]` the model says 0, C may say 1
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == (a == b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[0], &y[1]);
  if (s) {
    return 1;
  }
  return 0;
}
