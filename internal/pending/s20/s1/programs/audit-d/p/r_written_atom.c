// right
#include <cerastes.h>
struct P { int x; int y; };

struct P ga[3];
void set(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  ga[0].x = 4;
  CERASTES_INVARIANT(cerastes_owns(ga) && 1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { ga[i].x = 5; i++; }
  CERASTES_CHECK(ga[0].x == 4);
}
