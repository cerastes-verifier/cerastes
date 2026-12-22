// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (B): a handed-out `static` pointer local of another type than the declared-only function's output cell cannot cover it: accepted, and the block under the output is the caller's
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
  free(*p);
  *p = NULL;
  return 0;
}
