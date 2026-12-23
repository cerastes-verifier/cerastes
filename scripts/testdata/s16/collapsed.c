#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct two *s)
    CERASTES_REQUIRES(p != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int c = 0;
  struct two v = {0, 0};
  int *q = make(&c, &v);
  if (q == &v.a) {
    CERASTES_CHECK(v.b == 5);
  }
}
