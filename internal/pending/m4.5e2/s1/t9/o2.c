#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void reset_member(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = NULL;
}

void swap_member_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  free(p->q);
  p->q = NULL;
}
