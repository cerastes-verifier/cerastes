#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct leaf *makef(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && (r->x == NULL || cerastes_owns_block(r->x))))
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (l != NULL) { l->x = (int *)calloc(1, sizeof(int)); }
  return l;
}
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(v->b);
    v->b = makef();
    if (v->b != NULL) { int *t = v->b->x; v->b->x = NULL; if (t != NULL) { *t = i; } free(t); }
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
