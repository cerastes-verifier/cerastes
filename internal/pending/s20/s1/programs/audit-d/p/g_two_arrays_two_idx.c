// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P w[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 2;
  CERASTES_INVARIANT(1 <= i && i <= 3 && j == i + 1)
  CERASTES_DECREASES(4 - j)
  while (j < 4) { v[i].x = 5; w[j].x = 6; i++; j++; }
  CERASTES_CHECK(v[0].x == 0 && w[0].x == 0 && w[1].x == 0);
  return 0;
}
