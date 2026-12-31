// time
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P w[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P u[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { u[i].x = v[i].y; w[i].y = v[i].x; v[i].x = 3; i++; }
  return 0;
}
