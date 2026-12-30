// q1p_root_same_k.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b != NULL) { v->b->k = 7; }
  v->m = 5;
  struct mid *t = v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      v = t;
    }
    if (v != NULL && v->m > 100) {
      i = 2;
    }
    i = i + 1;
  }
  int r = 0;
  if (v != NULL && v->b != NULL) {
    r = v->b->k;
    CERASTES_CHECK(r == 7);
  }
  if (v != NULL) {
    if (v->b != NULL) {
      free(v->b->x);
      free(v->b);
    }
    free(v);
    v = NULL;
  }
  return r + (t != NULL);
}
