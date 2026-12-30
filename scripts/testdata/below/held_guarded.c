#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P ga[3];

void h(int c)
  CERASTES_REQUIRES(c == 1 ? cerastes_owns(ga) : 1)
  CERASTES_ENSURES(c == 1 ? cerastes_owns(ga) : 1)
{
  if (c == 1) {
    int e = ga[0].x;
    int i = 1;
    CERASTES_INVARIANT(c == 1 && 1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
    while (i < 3) {
      ga[i].x = 5;
      i = i + 1;
    }
    CERASTES_CHECK(ga[0].x == e);
  }
}
