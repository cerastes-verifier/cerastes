#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; };
struct G gs;
void f(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &gs.x) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.x = i;
      i = i + 1;
    }
  }
}
