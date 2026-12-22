#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct two *s)
    CERASTES_REQUIRES(p != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  *p = 7;
  s->b = 5;
  return p;
}
