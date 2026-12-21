// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): two loaded pointers are not stated (`owns(**pp)` is M8): `r == (*pp == *qq)` with `reads(*pp) && reads(*qq)` compares two loads, each a pointer of unknown position: refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char **pp, char **qq)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(*qq))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(*qq) && r == (*pp == *qq));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  char *q = &y[0];
  bool s = same(&p, &q);
  if (s) {
    return 1;
  }
  return 0;
}
