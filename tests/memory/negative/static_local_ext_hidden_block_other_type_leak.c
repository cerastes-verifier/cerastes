// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_ext_hidden_block_other_type.c
// Pins: record 0076 item 8: the block below the output of the declared-only function is the caller's: not freed, it is reported
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

long** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static long* last = NULL;
  return &last;
}

int use(void)
{
  int** p = get();
  (void)p;
  return 0;
}  // <- here
