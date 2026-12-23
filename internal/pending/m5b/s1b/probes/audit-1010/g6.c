#include <cerastes.h>
#include <stddef.h>
int bump(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
  CERASTES_GHOST(int before = y, twice = y + y);
  y = y + 5;
  CERASTES_CHECK(y == before + 5 && twice == before + before);
  return y;
}
