// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: the cell `x` holds 5 through the tied pointer, not 6
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: postcondition at the return of `use`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void keep(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp));

int use(void)
    CERASTES_ENSURES(r, r == 6)
{
  char x = 5;
  char *p = &x;
  keep(&p);
  return *p;  // <- here
}
