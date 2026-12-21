// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a tie through a pointer the contract re-points: `a->b == n && a->b->x == old(a->b->x)`: `a->b` is not tied to `old(a->b)` (it is re-pointed to `n`), so the deep tie names the cell of `n`'s leaf in one reading and of `o`'s in the other
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct leaf { char *x; };
struct mid { struct leaf *b; };

void swap_in(struct mid *a, struct leaf *o, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == o)
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == n && a->b->x == cerastes_old(a->b->x));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct leaf l1 = { &x[1] };
  struct leaf l2 = { &y[0] };
  struct mid m = { &l1 };
  swap_in(&m, &l1, &l2);
  return 1;
}
