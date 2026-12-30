#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
typedef void keep_fn(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(s->b) && s->b == NULL)
    CERASTES_ENSURES(cerastes_owns(s->b) && s->b == NULL);
static void keep(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(s->b) && s->b == NULL)
    CERASTES_ENSURES(cerastes_owns(s->b) && s->b == NULL)
{ s->b = NULL; }
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  free(v->b);
  v->b = NULL;
  int i = 0;
  keep_fn *fp = keep;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(fp == keep && v->b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    fp(v);
    if (v->b != NULL) { free(v->b->x); free(v->b); v->b = NULL; }
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
