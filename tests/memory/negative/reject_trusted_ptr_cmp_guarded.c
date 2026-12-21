// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a guarded atom is not stated: `n == 0 || reads(*a)` holds with no `a` cell when `n == 0`, so it does not show that `a` is not one past the end; `r == (a == b)` beside guarded atoms is refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b, int n)
    CERASTES_REQUIRES(n == 0 || (cerastes_reads(*a) && cerastes_reads(*b)))
    CERASTES_ENSURES(r, (n == 0 || (cerastes_reads(*a) && cerastes_reads(*b))) && r == (a == b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0], 0);
  if (s) {
    return 1;
  }
  return 0;
}
