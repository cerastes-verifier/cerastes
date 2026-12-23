#include "common.h"
struct one { int a; char c; };
static int *getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int g;
  return &g;
}

int *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

static int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct one s;
  s.a = 1;
  int *g = getg();
  int *q = make();
  if (q == &s.a) {
    CERASTES_CHECK(s.a == 5);
  } else if (q == g) {
    CERASTES_CHECK(s.a == 5);
  } else {
    CERASTES_CHECK(*q == 5);
  }
  return &s.a;
}

void use(void)
{
  int *p = get();
  *p = 2;
}
