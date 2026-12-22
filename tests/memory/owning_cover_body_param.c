// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a body that returns its owning int ** parameter hands the block of *p out in the cell: the clause is an ordinary block site, proved at the return and exempt in the leak row
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base leak (the block is held and not handed back)
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  *p = (int *)malloc(sizeof(int));
  if (*p != NULL) {
    **p = 1;
  }
  return p;
}
