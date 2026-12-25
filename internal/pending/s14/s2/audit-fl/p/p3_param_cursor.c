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
int f(struct node *h)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, r >= 0)
{
  int i = 0;
  struct node *g = h;
  CERASTES_INVARIANT(nodes(h) && 0 <= i && i <= INT_MAX - nodes_count(h))
  CERASTES_DECREASES(nodes_count(h))
  CERASTES_KEEPS(nodes_count(h) <= INT_MAX - i, cerastes_whole(nodes_count(h)) == i + nodes_count(h))
  while (h != NULL) { CERASTES_UNFOLD(nodes(h)); h = h->next; i++; }
  h = g;
  CERASTES_INVARIANT(nodes(h))
  CERASTES_DECREASES(nodes_count(h))
  while (h != NULL) { CERASTES_UNFOLD(nodes(h)); struct node *x = h->next; free(h); h = x; }
  CERASTES_UNFOLD(nodes(h));
  return i;
}
