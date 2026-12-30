// right
#include <cerastes.h>
struct P { int x; int y; };

enum K { DOWN = -1, UP = 1 };
int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 5; i += UP; }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
