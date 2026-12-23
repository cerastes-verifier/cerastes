// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the same for an `owning` `static` pointer and an output `owns(*r)` of an `int*` (a RULE CHANGE)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(void)
{
  CERASTES_OWNING static int* c = NULL;
  int** p = get();
  free(c);
  c = NULL;
  return p == NULL;
}
