// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(int c)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    if (c == i) { goto next; }
    v[i].x = 7;
    if (c == 9) { return v[0].x; }
next:
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
