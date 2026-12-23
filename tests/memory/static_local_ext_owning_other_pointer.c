// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the same test for pointer types: a wrapper that returns a `long**` hands no `int*` local out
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
  free(c);
  c = NULL;
  return pp != NULL;
}
