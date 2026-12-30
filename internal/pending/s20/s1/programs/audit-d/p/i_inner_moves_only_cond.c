// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 9)
  CERASTES_DECREASES(9 - i)
  while (i < 3)
  {
    v[i].x = 7;
    CERASTES_INVARIANT(1 <= i && i <= 8)
    CERASTES_DECREASES(8 - i)
    while (i++ < 7) { }
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
