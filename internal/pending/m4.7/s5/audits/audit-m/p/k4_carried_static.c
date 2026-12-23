#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct box { int *q CERASTES_OWNING; };

struct box *make(CERASTES_OWNING struct box *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void use(void)
{
  static struct box s;
  struct box v = {NULL};
  struct box *r = make(&v);
  if (r == &v) {
    free(r->q);
    free(v.q);
  } else {
    free(r->q);
    r->q = NULL;
    free(v.q);
  }
}
