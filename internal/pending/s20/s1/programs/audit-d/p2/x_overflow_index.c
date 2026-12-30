// wrong
#include <cerastes.h>
struct P { int x; int y; };
int tail(int n) CERASTES_REQUIRES(n >= 0)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = n;
  int c = 0;
  CERASTES_INVARIANT(0 <= c && c <= 5)
  CERASTES_DECREASES(5 - c)
  while (c < 5) { if (0 <= i && i < 4) { v[i].x = 7; } i += 2147483647; c++; }
  return 0;
}
