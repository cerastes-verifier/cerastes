// time
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P w[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P u[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 0;
  int j = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && j == i && k == i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { u[i].x = 1; w[j].x = 2; v[k].x = 3; i++; j++; k++; }
  return 0;
}
