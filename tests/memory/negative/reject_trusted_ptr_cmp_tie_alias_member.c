// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a frame tie spelled `b[0].q`: a subscript again (the member of `b[0]` is the member `b->q` that `b->q == q` designates)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct box { char *q; };

void tie(struct box *b, char *q)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b[0].q == cerastes_old(b[0].q) && b->q == q);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct box bx = { &x[1] };
  tie(&bx, &y[0]);
  return 1;
}
