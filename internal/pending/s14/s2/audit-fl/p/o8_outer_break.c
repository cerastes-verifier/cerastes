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
int f(struct node *h, int k)
    CERASTES_REQUIRES(nodes(h) && 0 <= k)
    CERASTES_ENSURES(r, nodes(h))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(h) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *n = h;
    int c = 0;
    CERASTES_INVARIANT(nodes(n) && 0 <= c && c <= INT_MAX - nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - c, cerastes_whole(nodes_count(n)) == c + nodes_count(n))
    while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; c++; }
    if (c == 5) break;
    if (n != NULL) return 2;
    i++;
  }
  return i;
}
