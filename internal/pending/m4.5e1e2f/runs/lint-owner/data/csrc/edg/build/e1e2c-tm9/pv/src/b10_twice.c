#include <cerastes.h>
struct S { int a[4]; int n; };
void f(struct S *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct S *q = p;
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*p) && cerastes_owns(p->a))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
}
