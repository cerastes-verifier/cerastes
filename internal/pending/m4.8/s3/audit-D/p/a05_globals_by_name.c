#include <cerastes.h>
struct S { int x; int y; };
static struct S g;
static struct S h;
static int k;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(h) && cerastes_owns(k) && h.x == 7 && g.y == 8 && k == 9)
    CERASTES_ENSURES(r, cerastes_owns(g) && cerastes_owns(h) && cerastes_owns(k) && r == 24)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { g.x = i; i += 1; }
  return h.x + g.y + k;
}
