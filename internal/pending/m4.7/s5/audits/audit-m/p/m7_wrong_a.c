#include "common.h"
static int *getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int g;
  return &g;
}

int *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
    CERASTES_ENSURES(r, r == NULL || *r == 5);

static int *get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  s.b = 1;
  int *g = getg();
  int *q = make();
  if (q == &s.b) {
    CERASTES_CHECK(s.b == 5);
  } else if (q == g) {
    CERASTES_CHECK(s.b == 5);
  } else if (q != NULL) {
    CERASTES_CHECK(*q == 5);
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  int *p = get(0);
  *p = 2;
}
