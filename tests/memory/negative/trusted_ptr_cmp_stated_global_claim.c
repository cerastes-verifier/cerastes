// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_global.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `r == 0` for `&g` itself
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `global_is_not_g`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int g;

bool is_g(int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == (a == &g));

int global_is_not_g(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  bool s = is_g(&g);
  return s ? 1 : 0;  // <- here
}
