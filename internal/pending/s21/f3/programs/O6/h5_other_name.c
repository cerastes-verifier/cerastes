#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct top { struct mid *c CERASTES_OWNING; int n; };
static struct leaf *make(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && r->x == NULL))
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  return l;
}
int f(void)
{
  struct top a = { NULL, 0 };
  a.c = (struct mid *)calloc(1, sizeof(struct mid));
  if (a.c == NULL) { return 0; }
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { free(a.c);
  a.c = NULL; return 0; }
  *q = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.c != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.c->b);
    a.c->b = make();
    if (a.c->b != NULL) { free(a.c->b->x); a.c->b->x = q; }
    i = i + 1;
  }
  CERASTES_CHECK(*q == 5);
  free(q);
  free(a.c->b);
  free(a.c);
  a.c = NULL;
  return 0;
}
int main(void) { return f(); }
