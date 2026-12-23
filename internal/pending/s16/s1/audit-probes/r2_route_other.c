#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, int c)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  static struct cell s;
  if (c == 2) {
    s.m = NULL;
    return &s.m;
  }
  *p = (int *)malloc(sizeof(int));
  if (*p != NULL) {
    **p = 1;
  }
  s.k = *p;
  return p;
}

void drop(void)
{
  int *c = NULL;
  int **q = make(&c, 0);
  (void)q;
}

void twice(void)
{
  int *c = NULL;
  int **q = make(&c, 0);
  free(*q);
  free(c);
}
