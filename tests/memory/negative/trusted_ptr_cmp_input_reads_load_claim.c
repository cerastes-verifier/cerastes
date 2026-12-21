// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_input_reads_load.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `*q` is 5, not 6
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `through_load`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *load(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && r == *pp);

int through_load(void)
    CERASTES_ENSURES(r, r == 6)
{
  int x = 5;
  int *p = &x;
  int *q = load(&p);
  return *q;  // <- here
}
