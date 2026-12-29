#include <cerastes.h>
struct w { const int a[3]; int n; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct w v = {{1, 2, 3}, 0};
  struct w *c = &v;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &v && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c->n = i;
    i++;
  }
  return c->a[1];
}
