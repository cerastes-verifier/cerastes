#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct mid g;
int main(void)
{
  g.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { free(g.b); g.b = NULL; return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b != NULL) { v->b->k = 7; v->b->x = (int *)malloc(sizeof(int)); }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL && v->b->x != NULL) { *v->b->x = i; }
    if (g.b != NULL) { g.b->k = 1; }
    g.m = i;
    if (i == 1) { break; }
    i = i + 1;
  }
  free(g.b);
  g.b = NULL;
  if (v->b != NULL) { free(v->b->x); }
  free(v->b);
  free(v);
  return 0;
}
