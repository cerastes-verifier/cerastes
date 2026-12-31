// wrong
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int n = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2)
  {
    CERASTES_INVARIANT(0 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].x = 3; i++; }
    i = 0;
    n++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
