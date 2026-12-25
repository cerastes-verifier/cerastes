#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
int f(struct node *h, int *q, int k)
    CERASTES_REQUIRES(nodes(h) && cerastes_owns(q) && cerastes_initialized(q))
    CERASTES_ENSURES(r, nodes(h) && cerastes_owns(q))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(q) && nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, true)
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); *q = n->value; n = n->next; i++; }
  return i;
}
