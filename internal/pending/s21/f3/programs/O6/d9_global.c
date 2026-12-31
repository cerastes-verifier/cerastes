#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct mid *v CERASTES_OWNING = NULL;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(v) && v == NULL)
    CERASTES_ENSURES(cerastes_owns(v) && v == NULL)
{
  v = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(v->b);
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (v->b != NULL) { int *q = v->b->x; v->b->k = (q == NULL) ? 1 : 0; }
    i = i + 1;
  }
  free(v->b);
  free(v);
  v = NULL;
  return 0;
}
int main(void) { return f(); }
