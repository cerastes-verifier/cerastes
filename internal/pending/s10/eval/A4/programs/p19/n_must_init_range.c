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

static void init(int *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(n == 2 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 0;
}
int f(void)
{
  int a[2];
  init(a, 2);
  return a[1];
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
