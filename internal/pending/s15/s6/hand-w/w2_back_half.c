#include <cerastes.h>
struct w { const int a[3]; };
void keep(struct w *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}
void f(struct w *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i < 4)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    keep(p);
    i++;
  }
}
