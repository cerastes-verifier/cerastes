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

static struct S *mk(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s != NULL) {
    s->x = 0;
  }
  return s;
}
int f(void)
{
  struct S *p = mk();
  if (p == NULL) {
    return 0;
  }
  int r = p->y;
  free(p);
  return r;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
