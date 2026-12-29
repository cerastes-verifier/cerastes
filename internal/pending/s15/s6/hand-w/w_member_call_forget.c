#include <cerastes.h>
struct w { const int a[3]; int n; };
void touch(struct w *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->n = 0;
}
void f(struct w *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(*p) && p->a[1] == 2)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    touch(p);
    i++;
  }
}
