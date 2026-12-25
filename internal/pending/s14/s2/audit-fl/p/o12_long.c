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
int f(struct node *h, long long w)
    CERASTES_REQUIRES(nodes(h) && 0 <= w && w < 1000)
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(nodes(n) && 0 <= w && w < 1000)
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS((unsigned char)w < 256, (long long)cerastes_whole(nodes_count(n)) + w >= -w && ~w <= 0)
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; }
  return 0;
}
