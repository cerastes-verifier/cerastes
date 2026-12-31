// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3 && i == 1)
  CERASTES_DECREASES(3 - n)
  while (n < 3) { v[i].x = 5; i = i + 0; n = n + 1; }
  return 0;
}
