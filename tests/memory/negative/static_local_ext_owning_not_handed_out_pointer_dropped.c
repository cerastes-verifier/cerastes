// expect: error leak @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_not_handed_out_pointer.c
// Pins: record 0076 item 8: the carried local may hold a block after the call: overwriting it without `free` drops it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(void)
{
  CERASTES_OWNING static int* c = NULL;
  int** p = get();
  if (c != NULL)
  {
    c = NULL;  // <- here
  }
  return p == NULL;
}
