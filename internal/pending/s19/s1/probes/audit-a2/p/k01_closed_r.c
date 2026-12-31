#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  return a;
}
void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = pick(y);
  *r = 1;
}
static struct big g;
int main(void)
{
  g.s.a = 1; g.s.b = 2; g.y = 3;
  f(&g.s, &g.y);
  g.s.a = 5;
  CERASTES_CHECK(g.s.a == 5);
  return 0;
}
