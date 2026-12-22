#include <cerastes.h>
#include <stdlib.h>

struct one {
  int x;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct one *s, CERASTES_OWNING struct one *t)
    CERASTES_REQUIRES(p != NULL && s != NULL && t != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int c = 0;
  struct one v = {0};
  struct one w = {0};
  int *q = make(&c, &v, &w);
  if (q == &c) {
    CERASTES_CHECK(w.x == 5);
  }
}
