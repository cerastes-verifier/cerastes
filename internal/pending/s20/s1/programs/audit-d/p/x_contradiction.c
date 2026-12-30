// wrong
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 2;
  CERASTES_INVARIANT(2 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = 7; v[1].x = 9; i++; }
  CERASTES_CHECK(false);
  return 0;
}
