// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_old_first.c
// Pins: 0037 item 12 as narrowed after Audit P2 (M4.6 session 9, question 663): the claim made wrong: the cell holds 5 through the tie, not 6
// Pre-registered before any run on frozen/p5: postcondition at the return of the caller, both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void keep(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old(*pp) == *pp);

int use(void)
    CERASTES_ENSURES(r, r == 6)
{
  char x = 5;
  char *p = &x;
  keep(&p);
  return *p;  // <- here
}
