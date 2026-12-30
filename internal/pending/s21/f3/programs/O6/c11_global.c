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
static struct mid g;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.b == NULL)
    CERASTES_ENSURES(cerastes_owns(g) && g.b == NULL)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(g.b);
    g.b = make();
    if (g.b != NULL) { free(g.b->x); g.b->x = NULL; }
    i = i + 1;
  }
  free(g.b);
  g.b = NULL;
  return 0;
}
int main(void) { return f(); }
