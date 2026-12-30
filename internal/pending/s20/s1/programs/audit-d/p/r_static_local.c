// right
#include <cerastes.h>
struct P { int x; int y; };

int get(void)
{
  static struct P v[3] = {{0, 1}, {0, 2}, {0, 3}};
  int i = 1;
  v[0].x = 4;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 5; i++; }
  CERASTES_CHECK(v[0].x == 4);
  return 0;
}
