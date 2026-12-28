#include <cerastes.h>
#include <stdlib.h>

struct pos {
  int x;
  int y;
};

void f(struct pos *p, struct pos *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
}

int heap_same(void)
{
  struct pos *p = (struct pos *)malloc(sizeof(struct pos));
  if (p == 0)
    return 0;
  p->x = 1;
  p->y = 2;
  f(p, p);
  free(p);
  return 0;
}

int local_same(void)
{
  struct pos s = {1, 2};
  f(&s, &s);
  return 0;
}
