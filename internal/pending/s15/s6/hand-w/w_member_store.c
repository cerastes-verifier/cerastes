#include <cerastes.h>
struct w { const int a[3]; int n; };
int f(void)
{
  struct w v = {{1, 2, 3}, 0};
  struct w *c = &v;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &v && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&c->a[0] = i;
    i++;
  }
  return 0;
}
