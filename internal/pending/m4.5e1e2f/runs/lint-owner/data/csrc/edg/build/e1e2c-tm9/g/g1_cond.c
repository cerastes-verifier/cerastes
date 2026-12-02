#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
void f(struct S *p, int n)
    CERASTES_REQUIRES((p == NULL || cerastes_owns(*p)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(p == NULL || cerastes_owns(*p))
{
  struct S *q = p;
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (p == NULL || cerastes_owns(*p)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p != NULL) {
      p->a[1] = i;
    }
    i += 1;
  }
}
