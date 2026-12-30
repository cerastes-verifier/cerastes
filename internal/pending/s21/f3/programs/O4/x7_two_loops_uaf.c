// WRONG (use after free): the first loop frees x and leaves it dangling, the second reads *x
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)calloc(1, sizeof(int));
  if (a.b->x == NULL) { free(a.b); return 0; }
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) { free(a.b->x); }
    a.m = i;
    i = i + 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 3)
  CERASTES_INVARIANT(a.b != NULL)
  CERASTES_DECREASES(3 - j)
  while (j < 3) {
    s = *a.b->x;
    a.m = j;
    j = j + 1;
  }
  free(a.b);
  a.b = NULL;
  return s;
}
