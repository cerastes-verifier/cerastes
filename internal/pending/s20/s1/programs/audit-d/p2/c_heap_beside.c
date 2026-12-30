// right
#include <cerastes.h>
struct P { int x; int y; };
#include <stdlib.h>
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  struct P *q = (struct P *)malloc(sizeof(struct P));
  int i = 1;
  if (q == NULL) { return 1; }
  q->x = 4;
  q->y = 4;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = 7; q->y = 5; i++; }
  CERASTES_CHECK(v[0].x == 0);
  free(q);
  return 0;
}
