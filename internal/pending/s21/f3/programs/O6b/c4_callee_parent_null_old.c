#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_REQUIRES(s->b == NULL || cerastes_owns_block(s->b))
    CERASTES_ENSURES(cerastes_owns(*s))
    CERASTES_ENSURES(s->b == cerastes_old(s->b) && (s->b == NULL || cerastes_owns_block(s->b)))
{ s->m = 1; }
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  free(v->b);
  v->b = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b == NULL) { touch(v); }
    if (v->b != NULL) { free(v->b); }
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
