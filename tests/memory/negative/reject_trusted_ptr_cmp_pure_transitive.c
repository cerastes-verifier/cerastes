// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the same through a second `pure` function: `eqq` applies `eqp`, whose body compares two pointers; `r == eqq(a, b)` is refused (the search follows the applications transitively)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

CERASTES_PURE bool eqp(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
{
  return a == b;
}

CERASTES_PURE bool eqq(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
{
  return eqp(a, b);
}

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == eqq(a, b));  // <- here

int main(void)
{
  char x = 0;
  char y = 0;
  return same(&x, &y) ? 1 : 0;
}
