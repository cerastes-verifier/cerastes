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
CERASTES_PURE bool good(int x) { return x > 0; }
int f(struct node *h, int k)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(good(k) || nodes_count(n) >= 0, k < 0 || cerastes_whole(nodes_count(n)) >= 0)
  while (n != NULL && good(k)) { CERASTES_UNFOLD(nodes(n)); n = n->next; }
  return 0;
}
