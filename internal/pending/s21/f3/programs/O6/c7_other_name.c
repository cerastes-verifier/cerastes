#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct leaf *make(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && r->x == NULL))
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  return l;
}
int f(void)
{
  struct mid a = { NULL, 0 };
  int *p = NULL;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { return 0; }
  *q = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.b);
    a.b = make();
    if (a.b != NULL) { p = a.b->x; a.b->x = q; }
    i = i + 1;
  }
  CERASTES_CHECK(*q == 5);
  free(q);
  free(a.b);
  a.b = NULL;
  return p == NULL ? 0 : 1;
}
int main(void) { return f(); }
