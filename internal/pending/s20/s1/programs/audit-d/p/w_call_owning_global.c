// right
#include <cerastes.h>
struct P { int x; int y; };

struct P ga[3];
void zero(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga))
{ ga[0].x = 0; }
void set(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { ga[i].x = 5; zero(); i++; }
}
