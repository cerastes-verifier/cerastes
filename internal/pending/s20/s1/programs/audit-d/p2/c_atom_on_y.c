// right: the written atom of one cell of an array element, no store of the array at all
#include <cerastes.h>
struct P { int x; int y; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P *q = &v[0];
  int i = 1;
  CERASTES_INVARIANT(cerastes_owns(*q) && 1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { q->y = 7; i++; }
  return 0;
}
