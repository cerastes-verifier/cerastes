// right
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  unsigned i = 2u;
  CERASTES_INVARIANT(i <= 2u)
  CERASTES_DECREASES(i)
  while (i > 0u) { v[i].x = 5; i += -1; }
  return 0;
}
