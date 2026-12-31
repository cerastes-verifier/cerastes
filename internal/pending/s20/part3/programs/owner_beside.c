// right
#include <cerastes.h>
struct P { int x; int y; };
#include <stdlib.h>
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    int *q = (int *)malloc(sizeof(int));
    v[i].x = 7;
    if (q != NULL) { *q = 4; v[i].y = *q; free(q); }
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
