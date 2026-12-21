// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a frame tie joined to a designation of the same place: `*pp == old(*pp) && *pp == q` is `P == old(P) && P == q` (the tie is a designation of `P`): two designations of one output joined by `&&` state `old(*pp) == q`, an input pair: refused by the chain rule
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && *pp == q);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  tie(&p, &y[0]);
  return 1;
}
