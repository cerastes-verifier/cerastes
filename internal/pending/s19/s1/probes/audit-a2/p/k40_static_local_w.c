#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void hook(void);
int f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*y))
{
  static int n = 0;
  if (n < 100) { n++; }
  int *r = pick(y);
  *r = 1;
  return n;
}
