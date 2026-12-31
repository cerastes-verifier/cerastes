// right: each iteration takes a leaf from a factory, uses and frees its x; the shell is freed by the next iteration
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.b);
    a.b = make(i);
    if (a.b != NULL) {
      free(a.b->x);
      a.b->x = NULL;
    }
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
