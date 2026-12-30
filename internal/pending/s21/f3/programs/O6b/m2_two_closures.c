#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct two { struct leaf *b CERASTES_OWNING; struct leaf *c CERASTES_OWNING; };
int f(void)
{
  struct two *v CERASTES_OWNING = (struct two *)calloc(1, sizeof(struct two));
  if (v == NULL) { return 0; }
  v->c = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->c != NULL) { free(v->c->x); v->c->x = (int *)calloc(1, sizeof(int)); }
    free(v->b);
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (v->b != NULL) { int *q = v->b->x; v->b->k = q == NULL; }
    i = i + 1;
  }
  free(v->b);
  if (v->c != NULL) { free(v->c->x); }
  free(v->c);
  free(v);
  return 0;
}
int main(void) { return f(); }
