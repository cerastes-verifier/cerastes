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

static struct node *one(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(n));
  return n;
}
static int take(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    return 0;
  }
  int r = n->value;
  struct node *t = n->next;
  free(n);
  CERASTES_UNFOLD(nodes(t));
  if (t != NULL) {
    abort();
  }
  return r;
}
int f(void)
{
  struct node *n = one();
  return take(n);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}
