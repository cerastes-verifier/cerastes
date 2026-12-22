// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0055 item 3 as amended by S16: an owning int ** parameter carries no block, so a function without a body hands the block of *r to its caller, whether the argument is null or a cell of the caller's
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base a false alarm at each free
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void from_null(void)
{
  int **q = NULL;
  int **p = make(q);
  free(*p);
}

void from_cell(void)
{
  int *c = NULL;
  int **p = make(&c);
  free(*p);
}
