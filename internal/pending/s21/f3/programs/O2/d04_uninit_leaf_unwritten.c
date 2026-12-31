// d04_uninit_leaf_unwritten.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)malloc(sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a.b->k = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
