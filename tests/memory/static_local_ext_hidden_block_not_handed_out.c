// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (B): a `static` pointer local of the type of the output cell that nobody hands out: accepted, and the block under the output is the caller's (the first form of the rule refused it: a RULE CHANGE)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r) && (*r == NULL || cerastes_owns_block(*r)));

int use(void)
{
  static int* last = NULL;
  int** p = get();
  free(*p);
  *p = NULL;
  last = NULL;
  return last != NULL;
}
