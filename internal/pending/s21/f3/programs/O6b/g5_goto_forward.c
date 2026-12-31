#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v->b == NULL || v->b->x == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 5) { goto skip; }
    free(v->b);
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  skip:
    if (v->b != NULL) { int *q = v->b->x; v->b->k = q == NULL; }
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
