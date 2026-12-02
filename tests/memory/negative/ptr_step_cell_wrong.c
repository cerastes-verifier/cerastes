// expect: error postcondition @ L16
// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/ptr_step_cell.c
// Pins: 0065 item 6: a wrong claim after a step through a cell ((*pp)++ claims *q == 3) and on an address-taken local (q++ with &q taken): each postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>

int pp_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  (*pp)++;
  return *q;  // <- here
}

int taken_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  [[maybe_unused]] int **pp = &q;
  q++;
  return *q;  // <- here
}
