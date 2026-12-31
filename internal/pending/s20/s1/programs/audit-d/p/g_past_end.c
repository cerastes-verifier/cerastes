// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {1, 4}, {2, 6}};
  int i = 7;
  CERASTES_INVARIANT(7 <= i && i <= 9)
  CERASTES_DECREASES(9 - i)
  while (i < 9) { if (i < 3) { v[i].x = 5; } i++; }
  CERASTES_CHECK(v[0].x == 0 && v[1].x == 1 && v[2].x == 2);
  return 0;
}
