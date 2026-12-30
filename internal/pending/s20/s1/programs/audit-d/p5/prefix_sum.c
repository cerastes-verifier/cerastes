// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= v[i - 1].x && v[i - 1].x <= i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = v[i - 1].x + 1; i++; }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
