// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a frame tie `P == old(P)` of an owned cell is accepted: `*pp == old(*pp)` beside `owns(*pp)` (a bodiless function that leaves the cell in place). REWRITTEN after Audit P (the narrowing of item 12 (iv)): the file also held `look(char **pp)` with `reads(*pp)` and `*pp == old(*pp)`, a tie of a cell the function does not own, now refused; that half is negative/reject_trusted_ptr_cmp_tie_reads.c. The name is kept (the claim twin names it)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P, before any run on frozen/p3: verifies in both modes (it verified on frozen/p2 with the `look` half)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void keep(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp));

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  char x = 5;
  char *p = &x;
  keep(&p);
  return *p;
}
