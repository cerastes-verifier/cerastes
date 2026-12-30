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
int main(void)
{
  struct big b = {{1, 2}, 3};
  f(&b.s, &b.y);
  b.s.a = 5;
  return 0;
}
