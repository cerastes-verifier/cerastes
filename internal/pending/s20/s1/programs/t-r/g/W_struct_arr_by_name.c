#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; }; struct P ga[3];
void f()
    CERASTES_REQUIRES(cerastes_owns(ga) && ga[1].y == 5)
    CERASTES_ENSURES(cerastes_owns(ga))
{

  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i].y = 9;
    i = i + 1;
  }
  CERASTES_CHECK(ga[1].y == 5);
}
