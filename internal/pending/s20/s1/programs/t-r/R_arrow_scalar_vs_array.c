#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[2] == 7)
    CERASTES_ENSURES(cerastes_owns(*p) && p->a[2] == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->n = i;
    i = i + 1;
  }
}
