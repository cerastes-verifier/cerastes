#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct ptrs { int *a; int *b; };
static int **get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ptrs s;
  return k ? &s.a : &s.b;
}
static int **getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int *g;
  return &g;
}

typedef int **maker(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(maker *make)
    CERASTES_REQUIRES(make != NULL)
{
  get(1);
  getg();
  int **q = make();
  free(*q);
}
