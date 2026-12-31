// right (bounds loose on purpose: emission only)
#include <cerastes.h>
struct P { int x; int y; };
int id(int a) CERASTES_ENSURES(r, r == a) { return a; }
int tail(int c)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P v2[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int a[4] = {0};
  int i = 1;
  int w = 0;
  int n = 0;
  int n1 = 0;
  int n2 = 0;
  CERASTES_INVARIANT(1 <= i && i <= 1000 && 0 <= n && n <= 3)
  CERASTES_DECREASES(3 - n)
  while (n < 3)
  {
    if (i < 4) { v[i].x = 5; }
    n1 = 0;
    CERASTES_INVARIANT(1 <= i && i <= 1000 && 0 <= n1 && n1 <= 2)
    CERASTES_DECREASES(2 - n1)
    while (n1 < 2) { n2 = 0; CERASTES_INVARIANT(1 <= i && 0 <= n2 && n2 <= 1 && i <= 1000) CERASTES_DECREASES(9 - n2) do { n2++; } while (n2 < 2 && i++ < 90); n1++; }
    n++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return w + a[0] * 0 + v2[0].x * 0 + n2 * 0;
}
