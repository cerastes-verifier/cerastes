#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell { int x; };
struct node { struct node *next; int value; };
struct onode { CERASTES_OWNING struct onode *next; int value; };

CERASTES_PREDICATE bool pos(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PURE int get(struct cell *c)
    CERASTES_REQUIRES(pos(c))
{
  return cerastes_unfolding(pos(c), c->x);
}

struct cell *mk(void)
    CERASTES_ENSURES(r, pos(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(pos(c));
  return c;
}

struct node *one(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(n));
  return n;
}

void drop(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    free(n);
  }
}
int main(void)
{
  struct node *x = one();
  struct node *y = (struct node *)malloc(sizeof(struct node));
  if (y == NULL) {
    abort();
  }
  y->value = 0;
  y->next = x;
  CERASTES_FOLD(nodes(y));
  drop(y);
  return 0;
}
