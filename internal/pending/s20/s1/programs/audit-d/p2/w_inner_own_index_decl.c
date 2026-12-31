// right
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
    v[i].y = 7;
    for (int j = 0; j < 4; j++) { v[j].x = 3; }
    i++;
  }
  CERASTES_CHECK(v[0].y == 2);
  return 0;
}
