#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct box { int *q CERASTES_OWNING; };
static struct box *getb(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct box s;
  return &s;
}

struct box *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void use(void)
{
  struct box *a = getb();
  struct box *q = make();
  if (q == a) {
    free(q->q);
    q->q = NULL;
  }
}
