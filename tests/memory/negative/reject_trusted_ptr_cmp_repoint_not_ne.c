// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P2 (B3: one cell under two place keys through a pointer the contract re-points): a tie spelled `!(a->b->x != old(a->b->x))` through `a->b`, which the same contract re-points to `n` (`a->b == n`): the classification is by operands and polarity, not by operator, so this is the refused tie through a re-pointed loaded pointer (the `==` spelling was refused already)
// Pre-registered from decision 0037 item 12 as narrowed a third time after Audit P2's B3 (M4.6 session 9, question 663), before any run on frozen/p5: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p4 the program verifies and returns 1 against `r == 0`: build/m4.6/s9/auditor-report-p2-1.md, probe audit-p2-probes/p/h1_repoint_not_ne.c)
#include <cerastes.h>
#include <stddef.h>

struct leaf { char *x; };
struct mid { struct leaf *b; };
struct leaf gl;

void swap_in(struct mid *a, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*a->b) && cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*n) && a->b == n && n->x == cerastes_old(n->x) && !(a->b->x != cerastes_old(a->b->x)));  // <- here

int f(void)
    CERASTES_REQUIRES(cerastes_owns(gl))
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct leaf l2 = { &y[0] };
  struct mid m = { &gl };
  gl.x = &x[1];
  swap_in(&m, &l2);
  return 1;
}
