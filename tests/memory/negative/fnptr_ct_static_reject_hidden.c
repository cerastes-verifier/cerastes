// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed.c
// Pins: record 0076 item 8 (B) (M8) with a contract type: a handed-out `static` pointer has the type of the output cell of the method for the type, under which the type hands over a block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int **cell_fn(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

int **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int *last = NULL;  // <- here
  return &last;
}

void take_cell(cell_fn *g)
    CERASTES_REQUIRES(g != NULL)
{
  int **p = g();
  free(*p);
  *p = NULL;
}
