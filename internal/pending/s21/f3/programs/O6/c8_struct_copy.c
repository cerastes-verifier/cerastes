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
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.b);
    struct mid t = { NULL, i };
    t.b = make();
    a = t;
    if (a.b != NULL) { q = a.b->x; }
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return q == NULL ? 0 : 1;
}
int main(void) { return f(); }
