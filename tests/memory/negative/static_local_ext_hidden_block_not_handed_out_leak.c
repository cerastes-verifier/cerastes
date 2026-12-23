// expect: error leak @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_hidden_block_not_handed_out.c
// Pins: record 0076 item 8: the block under the uncovered output is the caller's: not freed, it is reported
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

int use(void)
{
  static int* last = NULL;
  int** p = get();
  (void)p;
  last = NULL;
  return last != NULL;
}  // <- here
