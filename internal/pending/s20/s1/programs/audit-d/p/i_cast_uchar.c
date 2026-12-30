// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void) CERASTES_ENSURES(r, r == 0)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[(unsigned char)i].x = 5; i = (unsigned char)(i + 1); }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}
