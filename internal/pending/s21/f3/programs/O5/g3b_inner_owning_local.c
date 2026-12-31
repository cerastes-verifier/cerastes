#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct leaf *o CERASTES_OWNING = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (o == NULL) { return 0; }
  int s = 0;
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (o != NULL) { s = o->k; }
      *pz = j;
      j = j + 1;
    }
    if (o != NULL && i == 1) {
      if (i > 1) { free(o->x); }
      free(o);
      o = NULL;
    }
    i = i + 1;
  }
  if (o != NULL) { free(o->x); }
  free(o);
  o = NULL;
  return 0;
}
