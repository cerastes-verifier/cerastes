// wrong
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    v[i].x = 7; i++;
    CERASTES_INVARIANT(2 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].x = 8; i++; }
    CERASTES_CHECK(v[1].x == 8);
  }
  CERASTES_CHECK(v[1].x == 0);
  return 0;
}
