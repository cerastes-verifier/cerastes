#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
void empty_leaf(const struct leaf *p) CERASTES_REQUIRES(cerastes_reads(p->x)) CERASTES_ENSURES(cerastes_reads(p->x) && p->x == NULL);
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v->b != NULL) { empty_leaf(v->b); int *q = v->b->x; v->b->k = (q == NULL) ? 1 : 0; }
    free(v->b);
    v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
  }
  free(v->b);
  free(v);
  return 0;
}
int main(void) { return f(); }
