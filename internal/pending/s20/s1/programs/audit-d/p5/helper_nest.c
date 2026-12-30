// right
#include <cerastes.h>
struct P { int x; int y; };
struct P ga[4];
void h(int m) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  int j = 0;
  ga[0].x = 3;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= j && j <= 3)
  CERASTES_DECREASES(3 - j)
  while (j < 3)
  {
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
    while (i < 4) { ga[i].x = 7; i++; if (m == 1) { break; } }
    j++;
  }
  CERASTES_CHECK(ga[0].x == 3);
}
