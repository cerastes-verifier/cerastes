// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1 (0054 item 2): a contract type that borrows a block through a load and says it is the same one (`*pp == cerastes_old(*pp)`): the implementer meets it, the caller frees its block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void reset_fn(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns_block(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns_block(*pp));

void reset(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns_block(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns_block(*pp))
{
  **pp = 0;
}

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

int use(void)
{
  return apply(reset);
}
