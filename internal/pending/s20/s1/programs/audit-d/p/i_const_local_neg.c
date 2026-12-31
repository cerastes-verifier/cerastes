// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  const int c = -1;
  int i = 2;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(i)
  while (i > 0) { v[i].x = 5; i = i + c; }
  return 0;
}
