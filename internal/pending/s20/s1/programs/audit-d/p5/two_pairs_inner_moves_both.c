// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int k = 2;
  int n = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 2 <= k && k <= 4 && 0 <= n && n <= 3)
  CERASTES_DECREASES(3 - n)
  while (n < 3)
  {
    if (i < 4) { v[i].x = 7; }
    if (k < 4) { v[k].y = 7; }
    CERASTES_INVARIANT(1 <= i && i <= 4 && 2 <= k && k <= 4)
    CERASTES_DECREASES(8 - i - k)
    while (i < 4 && k < 4) { i++; k++; }
    n++;
  }
  CERASTES_CHECK(v[0].x == 0 && v[1].y == 4);
  return 0;
}
