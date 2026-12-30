// wrong
#include <cerastes.h>
struct P { int x; int y; };
int tail(int n)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = n;
  int c = 0;
  CERASTES_INVARIANT(0 <= c && c <= 5)
  CERASTES_DECREASES(5 - c)
  while (c < 5) { v[i].x = 7; if (i < 2000) { i++; } c++; }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
