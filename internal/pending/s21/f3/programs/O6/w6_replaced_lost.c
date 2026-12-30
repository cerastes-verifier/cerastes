#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int *y CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b == NULL) { free(v); return 0; }
  v->b->y = (int *)calloc(1, sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL) { free(v->b->x); free(v->b->y); free(v->b); }
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (v->b != NULL) { v->b->y = (int *)calloc(1, sizeof(int)); }
    i = i + 1;
  }
  if (v->b != NULL) { free(v->b->x); free(v->b); }
  free(v);
  return 0;
}
int main(void) { return f(); }
