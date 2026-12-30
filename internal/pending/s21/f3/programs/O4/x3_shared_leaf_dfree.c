// WRONG (double free): a.b->x and c.b->x are one block; the loop frees both
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct mid c = { NULL, 0 };
  c.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL || c.b == NULL) { free(a.b); free(c.b); return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  c.b->x = a.b->x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || (a.b == NULL && c.b == NULL))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    if (c.b != NULL) {
      free(c.b->x);
      free(c.b);
      c.b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
