// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_hidden_block_not_handed_out.c
// Pins: record 0076 item 8 (B) (M8): a handed-out `static` local that brings no block has the type of the declared-only function's output cell, under which its contract hands over a block: that block would be lost
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* last = NULL;  // <- here
  return &last;
}

int use(void)
{
  int** p = get();
  free(*p);
  *p = NULL;
  return 0;
}
