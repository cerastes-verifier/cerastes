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

static int sumy(const struct S *p, int n)
    CERASTES_REQUIRES(n == 2 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return p[1].y;
}
int f(void)
{
  struct S a[2];
  a[0].x = 0;
  a[0].y = 0;
  a[1].x = 0;
  return sumy(a, 2);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
