// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3 && v[0].x == 0)
  CERASTES_DECREASES(3 - n)
  while (n < 3)
  {
    int i = 1;
    CERASTES_INVARIANT(1 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].x = n; i++; }
    CERASTES_CHECK(v[0].x == 0);
    i = 2;
    v[1].x = 9;
    CERASTES_INVARIANT(2 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].x = n; i++; }
    CERASTES_CHECK(v[1].x == 9);
    n++;
  }
  return 0;
}
