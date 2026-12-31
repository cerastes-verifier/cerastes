#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int main(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b == NULL) { free(v); return 0; }
  v->b->x = (int *)malloc(sizeof(int));
  if (v->b->x == NULL) { free(v->b); free(v); return 0; }
  *v->b->x = 0;
  struct mid *w CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL && v != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL && v->b->x != NULL) { *v->b->x = i; }
    if (i == 2) { w = v; v = NULL; break; }
    i = i + 1;
  }
  if (v != NULL) { if (v->b != NULL) { free(v->b->x); } free(v->b); free(v); }
  if (w != NULL) { if (w->b != NULL) { free(w->b->x); } free(w->b); free(w); }
  return 0;
}
