#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct leaf *v CERASTES_OWNING = NULL;
  struct leaf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*pv != NULL) {
      free(v->x);
      free(v);
      v = NULL;
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      v = NULL;
      j = j + 1;
    }
    i = i + 1;
  }
  return 0;
}
