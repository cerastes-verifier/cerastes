// expect: error permission @ L16
// record 0078 item 3 (S15, question 1522): the other line that was refused here is accepted
// mode: c23, c++20
// twin: tests/memory/owns_inner_const_cell.c
// Pins: 0045 item 13 (0040 item 2, P70 Q2): owns(*pp) with int *const *pp: the cell is const, rejected (owns(**pp) alone is accepted, owns_inner_const_cell.c).  Since record 0078 item 3 (S15, question 1522): the atom over a `const` place is accepted and the call that must give `write` on a `const` object fails; its `ensures` now says `*pp == old(*pp)`, as the sibling `reject_owns_const_inner.c` does
#include <cerastes.h>

void set(int *const *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp));

void use(void)
{
  int x = 0;
  int *const p = &x;
  set(&p);
}
