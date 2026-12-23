// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_other_pointer.c
// Pins: record 0076 item 8: the accepted `owning` local may hold a block after the call: overwriting it without `free` drops it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

long** get_long(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

long** wrap_long(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  return get_long();
}

int use(void)
{
  CERASTES_OWNING static int* c = NULL;
  long** pp = get_long();
  if (pp != NULL)
  {
    *pp = NULL;
  }
  if (c != NULL)
  {
    c = NULL;  // <- here
  }
  return pp != NULL;
}
