// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a frame tie spelled with a subscript, `pp[0] == old(pp[0])` beside `*pp == q`: `pp[0]` and `*pp` are one cell, so the tie is a designation of that cell, and `*pp == q` ties it to `q` (the model calls `&x[1]` and `&y[0]` different where C may not): refused as a tie not in canonical form (no subscript)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && pp[0] == cerastes_old(pp[0]) && *pp == q);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  tie(&p, &y[0]);
  return 1;
}
