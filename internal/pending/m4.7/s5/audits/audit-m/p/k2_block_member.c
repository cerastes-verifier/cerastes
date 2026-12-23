#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct pp { int *m; int n; };
static struct pp *getp(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct pp s;
  return &s;
}

struct pp *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, r->m == NULL || cerastes_owns_block(r->m));

void use(void)
{
  struct pp *a = getp();
  struct pp *q = make();
  if (q == a) {
    free(q->m);
    free(a->m);
  }
}
