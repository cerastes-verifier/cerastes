// right
#include <cerastes.h>
struct P { int x; int y; };
#include <string.h>
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = 7; memset(v, 0, sizeof v); i++; }
  return 0;
}
