// right: a.b is replaced by a calloc-ed block each iteration, and the member of the fresh block is read and freed (null)
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.b);
    a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (a.b != NULL) {
      free(a.b->x);
    }
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
