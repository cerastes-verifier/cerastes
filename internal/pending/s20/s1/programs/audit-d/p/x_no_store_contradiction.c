// wrong
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 9;
  CERASTES_INVARIANT(9 <= i && i <= 12)
  CERASTES_DECREASES(12 - i)
  while (i < 12) { if (i < 4) { v[i].x = 7; } i++; }
  CERASTES_CHECK(false);
  return 0;
}
