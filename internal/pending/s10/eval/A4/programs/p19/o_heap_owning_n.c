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

static int last(int *p CERASTES_OWNING_N(n), int n)
    CERASTES_REQUIRES(n == 2)
{
  int r = 0;
  if (p != NULL) {
    r = p[1];
  }
  free(p);
  return r;
}
int f(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p != NULL) {
    p[0] = 0;
  }
  return last(p, 2);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
