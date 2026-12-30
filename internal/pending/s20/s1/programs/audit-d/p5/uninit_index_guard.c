// right
#include <cerastes.h>
struct P { int x; int y; };
int tail(int c)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i;
  int n = 0;
  if (c == 1) { i = 1; }
  CERASTES_INVARIANT(0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) { v[1].y = 7; n++; if (n == 3) { i = 1; v[i].x = 4; } }
  return 0;
}
