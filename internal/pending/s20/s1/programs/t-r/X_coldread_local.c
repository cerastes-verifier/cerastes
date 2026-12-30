#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; };
void use(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  *q = 1;
}
void f(void)
{
  struct G g = {1, 2};
  use(&g.x);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g.x = i;
    i = i + 1;
  }
  CERASTES_CHECK(g.y == 2);
}
