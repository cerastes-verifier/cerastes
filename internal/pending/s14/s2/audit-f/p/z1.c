#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
void f(struct node *b)
    CERASTES_REQUIRES(nodes(b) && b != NULL)
{
  CERASTES_UNFOLD(nodes(b));
  struct node *a = b->next;
  if (a != NULL) {
    CERASTES_UNFOLD(nodes(a));
    b->next = a->next;
    a->next = b;
    CERASTES_FOLD(nodes(b));
    CERASTES_FOLD(nodes(a));
    CERASTES_UNFOLD(nodes(a));
    CERASTES_CHECK(1 == 2);
  }
}
