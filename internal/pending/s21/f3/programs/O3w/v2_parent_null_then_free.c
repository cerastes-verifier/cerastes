// v2_parent_null_then_free.c: right: the parent is null at the loop's entry and no iteration stores one
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      if (off) { *a.b->x = 2; }
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b); }
  return 0;
}
