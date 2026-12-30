#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void tidy(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && (s->b == NULL || (cerastes_owns_block(s->b) && (s->b->x == NULL || cerastes_owns_block(s->b->x)))))
    CERASTES_ENSURES(cerastes_owns(*s) && (s->b == NULL || (cerastes_owns_block(s->b) && (s->b->x == NULL || cerastes_owns_block(s->b->x)))))
{
  s->m = 1;
}
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && off == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (off && v->b != NULL) { free(v->b->x); v->b->x = NULL; }
    tidy(v);
    i = i + 1;
  }
  if (v->b != NULL) { free(v->b->x); free(v->b); }
  free(v);
  return 0;
}
int main(void) { return f(); }
