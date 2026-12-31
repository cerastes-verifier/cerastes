#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  int *cur = &z;
  int **pc = &cur;
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_INVARIANT(cur == &z)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    **pc = i;
    if (a.b != NULL) {
      if (off) { a.b->x = (int *)malloc(sizeof(int)); }
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return z;
}
