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

static int rd(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  int r = *p;
  free(p);
  return r;
}
int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  return rd(p);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
