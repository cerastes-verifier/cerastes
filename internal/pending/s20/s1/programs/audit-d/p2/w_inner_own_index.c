// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= j && j <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    v[i].x = 7;
    j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 4)
    CERASTES_DECREASES(4 - j)
    while (j < 4) { v[j].x = 3; j++; }
    i++;
  }
  return 0;
}
