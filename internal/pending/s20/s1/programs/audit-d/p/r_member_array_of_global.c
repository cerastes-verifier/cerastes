// right
#include <cerastes.h>
struct P { int x; int y; };

struct G { struct P a[3]; int n; };
struct G g;
void set(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { g.a[i].x = 5; i++; }
}
