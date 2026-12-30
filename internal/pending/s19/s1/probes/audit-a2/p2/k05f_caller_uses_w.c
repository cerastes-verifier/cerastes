#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_live(y))
{
  int *r = pick(y);
  *r = 1;
}
int main(void)
{
  struct S s = {1, 2};
  int *y = (int *)malloc(sizeof(int));
  if (y == NULL) { return 1; }
  *y = 3;
  f(&s, y);
  int v = *y;
  return v == 3 ? 0 : 1;
}
