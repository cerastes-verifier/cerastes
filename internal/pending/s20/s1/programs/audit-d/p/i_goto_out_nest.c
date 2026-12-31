// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(int m)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= j && j <= 3)
  CERASTES_DECREASES(3 - j)
  while (j < 3)
  {
    CERASTES_INVARIANT(1 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4)
    {
      v[i].x = j;
      if (m == i) { goto done; }
      i++;
      if (m == 7) { break; }
      if (m == 8) { continue; }
    }
    j++;
  }
done:
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
