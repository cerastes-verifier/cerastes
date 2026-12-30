#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
typedef void refill_fn(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_REQUIRES(s->b == NULL || cerastes_owns_block(s->b))
    CERASTES_ENSURES(cerastes_owns(*s))
    CERASTES_ENSURES(s->b == NULL || cerastes_owns_block(s->b));
static void refill(struct mid *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_REQUIRES(s->b == NULL || cerastes_owns_block(s->b))
    CERASTES_ENSURES(cerastes_owns(*s))
    CERASTES_ENSURES(s->b == NULL || cerastes_owns_block(s->b))
{ if (s->b != NULL) { free(s->b->x); free(s->b); } s->b = (struct leaf *)calloc(1, sizeof(struct leaf)); }
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  refill_fn *fp = refill;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(fp == refill)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL) { free(v->b->x); free(v->b); }
    v->b = NULL;
    fp(v);
    if (v->b != NULL) { free(v->b->x); v->b->x = NULL; }
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
