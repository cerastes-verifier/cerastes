// a walk beside two instances of one nullable predicate, whose leak rows at the method's end are counted (`(a == b) ? (2 * write) : write`, record 0074 item 10; Audit FL, finding 3)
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
int f(struct node *h, struct node *g)
    CERASTES_REQUIRES(nodes(h) && nodes(g))
    CERASTES_ENSURES(r, nodes(h) && nodes(g) && nodes_count(h) == cerastes_old_value(nodes_count(h)))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(h)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; i++; }
  return i;
}
