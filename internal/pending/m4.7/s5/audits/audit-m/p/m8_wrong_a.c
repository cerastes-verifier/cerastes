#include "common.h"
struct ptrs { int *a; int *b; };
static int **getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int *g;
  return &g;
}

int **make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == NULL);

static int **get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ptrs s;
  s.b = NULL;
  int **g = getg();
  int **q = make();
  if (q == &s.b) {
    CERASTES_CHECK(s.b == NULL);
  } else if (q == g) {
    CERASTES_CHECK(s.b == NULL);
  } else {
    CERASTES_CHECK(*q == NULL);
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  int **p = get(0);
  *p = NULL;
}
