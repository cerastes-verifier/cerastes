// audit B probe: a callee steps an owning member through a pointer to the structure, caller frees
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void stepm(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(b->q) && b->q != NULL)
    CERASTES_ENSURES(cerastes_owns(b->q))
{
  b->q++;
}

void stepcell(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  (*pp)++;
}

int m1(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  stepm(&s);
  return 0;
}

int m2(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  *s.q = 1;
  stepcell(&s.q);
  return 0;
}
