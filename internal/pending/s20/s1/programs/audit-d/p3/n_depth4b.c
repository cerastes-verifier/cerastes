// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int n = 0;
  int m = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= n && n <= 2 && 0 <= m && m <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2)
  {
    m = 0;
    CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= m && m <= 2)
    CERASTES_DECREASES(2 - m)
    while (m < 2)
    {
      CERASTES_INVARIANT(1 <= i && i <= 4)
      CERASTES_DECREASES(4 - i)
      while (i < 4)
      {
        v[i].x = 3;
        CERASTES_INVARIANT(1 <= i && i <= 3)
        CERASTES_DECREASES(4 - i)
        do { i++; if (i < 3) { v[i].x = 1; } else { break; } } while (i < 3);
      }
      m++;
    }
    n++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
