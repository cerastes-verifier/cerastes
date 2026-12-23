#include "common.h"
static int *get2(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two t;
  return k ? &t.a : &t.b;
}

int *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

static int *get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  s.b = 1;
  int *t = get2(0);
  int *q = make();
  if (q == &s.b) {
    CERASTES_CHECK(s.b == 5);
  } else if (q == t) {
    CERASTES_CHECK(s.b == 5);
  } else {
    CERASTES_CHECK(*q == 5);
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  int *p = get(0);
  *p = 2;
}
