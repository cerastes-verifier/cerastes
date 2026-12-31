// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = -2;
  CERASTES_INVARIANT(-2 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (i >= 1) { v[i].x = 5; } i++; }
  return 0;
}
