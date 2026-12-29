#include <cerastes.h>
#include <stdlib.h>
struct w { const int a[3]; int n; };
void f(struct w *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i < 4)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&p->a[i] = i;
    i++;
  }
}
