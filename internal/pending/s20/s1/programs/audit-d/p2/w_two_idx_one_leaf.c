// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 2;
  CERASTES_INVARIANT(1 <= i && i <= 3 && j == i + 1)
  CERASTES_DECREASES(4 - j)
  while (j < 4) { v[i].x = 7; v[j].x = 3; i++; j++; }
  return 0;
}
