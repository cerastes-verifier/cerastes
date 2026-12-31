#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

union u { struct mid s; struct leaf *q; };
int f(void)
{
  union u v;
  v.s.b = NULL;
  v.s.m = 0;
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v.s.b != NULL) {
      if (off) { free(v.s.b->x); }
      free(v.s.b);
    }
    v.q = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
  }
  free(v.s.b);
  return 0;
}
