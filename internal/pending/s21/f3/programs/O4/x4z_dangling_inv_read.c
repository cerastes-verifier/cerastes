// WRONG (use after free): x is freed before the loop, and an invariant and the body read *x
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  if (a.b->x == NULL) { free(a.b); return 0; }
  *a.b->x = 5;
  int *q = a.b->x;
  free(q);
  int s = 0;
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pz == &z)
  CERASTES_INVARIANT(a.b != NULL && a.b->x != NULL && *a.b->x == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return s;
}
