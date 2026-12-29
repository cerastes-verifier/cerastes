#include <cerastes.h>
struct w { const int a[3]; };
void f(struct w *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct w *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_owns(*c) && c == p && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
