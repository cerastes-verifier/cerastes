// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (A) to (C) with contract types: a `static` pointer that nobody hands out, beside the method for a type whose outputs are a pointer cell of that type and its block: accepted (one kind of owned output per file, for the run time; the siblings are `_owning` and `_nested`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int **cell_fn(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

int take_cell(cell_fn *g)
    CERASTES_REQUIRES(g != NULL)
{
  static int *last = NULL;
  int **p = g();
  free(*p);
  *p = NULL;
  CERASTES_CHECK(p != &last);
  last = NULL;
  return last == NULL;
}
