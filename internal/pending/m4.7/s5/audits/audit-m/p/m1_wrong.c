#include "common.h"
static int *get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  return k ? &s.a : &s.b;
}

int *make(CERASTES_OWNING struct two *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int *sa = get(1);
  *sa = 1;
  struct two v = {1, 2};
  int *q = make(&v);
  if (q == &v.a) {
    CERASTES_CHECK(v.b == 5);
  } else if (q == &v.b) {
    CERASTES_CHECK(v.a == 5);
  } else if (q == sa) {
    CERASTES_CHECK(v.b == 5);
  } else {
    CERASTES_CHECK(*sa == 5);
  }
}
