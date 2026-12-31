// WRONG (double free): the loop frees x and keeps the shell with x dangling; freed again after the loop
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

CERASTES_OWNING struct leaf *make(int v)
{
  struct leaf *b = (struct leaf *)malloc(sizeof(struct leaf));
  if (b == NULL) { return NULL; }
  b->k = v;
  b->x = (int *)malloc(sizeof(int));
  if (b->x != NULL) { *b->x = v; }
  return b;
}

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = make(1);
  if (a.b == NULL) { return 0; }
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pz == &z)
  CERASTES_INVARIANT(a.b != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) { free(a.b->x); }
    z = i;
    i = i + 1;
  }
  free(a.b->x);
  free(a.b);
  a.b = NULL;
  return 0;
}
