// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_desig_not_ne.c
// Pins: 0037 item 12 as narrowed after Audit P2 (M4.6 session 9, question 663): the claim made wrong: `*q` is 5, not 6
// Pre-registered before any run on frozen/p5: postcondition at the return of the caller, both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *id(char *a)
    CERASTES_ENSURES(r, !(r != a));

int use(void)
    CERASTES_ENSURES(r, r == 6)
{
  char x[1] = {5};
  char *q = id(&x[0]);
  return *q;  // <- here
}
