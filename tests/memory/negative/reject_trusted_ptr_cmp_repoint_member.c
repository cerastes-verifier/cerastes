// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P2 (B3: one cell under two place keys through a pointer the contract re-points): the same through a member: `bx->slot == pp` re-points the loaded `bx->slot`, then `*pp == old(*pp)` and `*bx->slot == q` name one cell by two keys
// Pre-registered from decision 0037 item 12 as narrowed a third time after Audit P2's B3 (M4.6 session 9, question 663), before any run on frozen/p5: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p4 the program verifies and returns 1 against `r == 0`: build/m4.6/s9/auditor-report-p2-1.md, probe audit-p2-probes/p/b4g_repoint_member.c)
#include <cerastes.h>
#include <stddef.h>

struct box { char **slot; };
char *c1;

void f5(struct box *bx, char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*bx) && cerastes_owns(*bx->slot) && cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*bx) && cerastes_owns(*pp) && bx->slot == pp && *pp == cerastes_old(*pp) && *bx->slot == q);  // <- here

int f(void)
    CERASTES_REQUIRES(cerastes_owns(c1))
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  struct box b = { &c1 };
  f5(&b, &p, &y[0]);
  return 1;
}
