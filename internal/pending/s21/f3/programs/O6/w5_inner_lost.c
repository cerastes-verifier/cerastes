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
  v->b->x = (int *)calloc(1, sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL && i == 2) { free(v->b->x); v->b->x = NULL; }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) { if (v->b != NULL) { free(v->b); v->b = NULL; } j = j + 1; }
    i = i + 1;
  }
  free(v);
  return 0;
}
int main(void) { return f(); }
