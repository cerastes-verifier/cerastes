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

CERASTES_PURE int len(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r >= 0)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : (len(n->next) < 1000 ? len(n->next) + 1 : 1000));
}
void drop_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(len(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
  }
  CERASTES_UNFOLD(nodes(n));
}
int main(void)
{
  struct node *x = one();
  drop_all(x);
  return 0;
}
