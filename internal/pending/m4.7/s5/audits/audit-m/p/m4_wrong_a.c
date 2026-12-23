#include "common.h"
static int *getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int g;
  return &g;
}

typedef int *maker(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

static int *get(maker *f, int k)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  s.b = 1;
  int *g = getg();
  int *q = f();
  if (q == &s.b) {
    CERASTES_CHECK(s.b == 5);
  } else if (q == g) {
    CERASTES_CHECK(s.b == 5);
  } else {
    CERASTES_CHECK(*q == 5);
  }
  return k ? &s.a : &s.b;
}

void use(maker *f)
    CERASTES_REQUIRES(f != NULL)
{
  int *p = get(f, 0);
  *p = 2;
}
