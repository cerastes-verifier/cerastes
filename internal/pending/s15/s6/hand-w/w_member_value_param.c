#include <cerastes.h>
struct w { const int a[3]; int n; };
void f(struct w *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(*p) && p->a[1] == 2)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->n = i;
    i++;
  }
}
