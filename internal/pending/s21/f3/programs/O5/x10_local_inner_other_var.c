#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  struct leaf *v = NULL;
  struct leaf **pv = &v;
  int off = 0;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(i == 0 || a.b == NULL)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (a.b != NULL) { s = a.b->k; }
      v = NULL;
      j = j + 1;
    }
    if (a.b != NULL) {
      if (off) { free(a.b->x); }
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return s != 0 && *pv == NULL;
}
