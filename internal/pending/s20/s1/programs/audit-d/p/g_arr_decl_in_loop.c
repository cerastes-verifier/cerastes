// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3 && 0 <= i && i <= 3 && n == i)
  CERASTES_DECREASES(3 - n)
  while (n < 3)
  {
    struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
    v[i].x = 5;
    i++;
    int k = 1;
    CERASTES_INVARIANT(1 <= k && k <= 4)
    CERASTES_DECREASES(4 - k)
    while (k < 4) { v[k].y = 5; k++; }
    CERASTES_CHECK(v[0].y == 2);
    n++;
  }
  return 0;
}
