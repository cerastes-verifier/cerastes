// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): pure_ne.c: an application of a `pure` function whose body compares two pointers (a pure body compares by identity and carries no row): `r == eqp(a, b)` in a bodiless `ensures` is refused at any position, with no stated escape (the application is not mapped to the callee's atoms: M8). Refused at the application in the `ensures` (the first run says which line carries it)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

CERASTES_PURE bool eqp(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
{
  return a == b;
}

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == eqp(a, b));  // <- here

int main(void)
{
  char x = 0;
  char y = 0;
  return same(&x, &y) ? 1 : 0;
}
