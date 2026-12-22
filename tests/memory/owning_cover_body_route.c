// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a body where a cell (the owning int ** parameter) covers beside a static structure with two leaves of the result's type: the postcondition, the return rows and the leak row name one pointer, *r
// Pre-registered from record 0055 item 3, "The read of a covered place" (Audit A, finding 1) before any run with the fix: verified; on frozen/a1 the internal check and a false leak (measured by Audit A on its probe r1, this program)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, int c)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  static struct cell s;
  if (c == 2) {
    s.m = NULL;
    return &s.m;
  }
  *p = (int *)malloc(sizeof(int));
  if (*p != NULL) {
    **p = 1;
  }
  return p;
}
