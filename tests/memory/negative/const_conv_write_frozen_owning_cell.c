// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_conv_owning.c
// Pins: the frozen cell of a `const` `owning` pointer local: a callee that owns it through `(int **)` is not lent it
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

// Another unit defines it: it may store into the cell it is given.
void take_cell(int **q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q));

void f(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  take_cell((int **)&p);  // <- here
  free(p);
}
