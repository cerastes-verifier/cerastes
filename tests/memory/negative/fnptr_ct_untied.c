// expect: error permission @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_tied.c
// Pins: record 0076 item 1 (0054 item 2): a contract type is read as a contract without a body: a block borrowed through a load that is not tied to the one taken is `permission` at the type's `ensures`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void reset_fn(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns_block(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns_block(*pp));  // <- here

int apply(reset_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 1;
  f(&p);
  free(p);
  return 0;
}
