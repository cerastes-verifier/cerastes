#include <cerastes.h>
#include <stdlib.h>
struct P { int x; int y; };
struct node { int k; long l; };
struct lnode { long k; long l; };
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    struct node *q = (struct node *)malloc(sizeof(struct node));
    v[i].x = 7;
    free(q);
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return 0;
}
