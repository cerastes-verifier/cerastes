// expect: error permission @ L16
// record 0078 item 3 (S15, question 1522): the other line that was refused here is accepted
// mode: c23, c++20
// twin: tests/memory/owns_inner_const_cell.c
// Pins: 0045 item 13 (0040 item 2): owns of a const place at its own level: owns(**pp) with const int **pp is rejected (the contract could write a const object).  Since record 0078 item 3 (S15, question 1522): the atom over a `const` place is accepted and the call that must give `write` on a `const` object fails
#include <cerastes.h>

void set(const int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp));

void use(void)
{
  const int c = 1;
  const int *p = &c;
  set(&p);
}
