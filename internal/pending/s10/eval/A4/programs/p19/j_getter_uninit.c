#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };
struct cell { int x; };
struct node { struct node *next; int value; };

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PURE int get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}
static int take(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, r == cerastes_old_value(get(c)))
{
  CERASTES_UNFOLD(cell(c));
  int r = c->x;
  free(c);
  return r;
}
int f(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    return 0;
  }
  CERASTES_FOLD(cell(c));
  return take(c);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
