#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { free(a.b); a.b = NULL; return 0; }
  *q = 5;
  a.b->x = q;
  int off = 0;
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (off) { free(a.b->x); a.b->x = NULL; }
    a.b->k = i;
    z = i;
    i = i + 1;
  }
  CERASTES_CHECK(*q == 5);
  free(q);
  free(a.b);
  a.b = NULL;
  return *pz;
}
