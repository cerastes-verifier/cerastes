// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3];
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = 2; i++; }
  return 0;
}
