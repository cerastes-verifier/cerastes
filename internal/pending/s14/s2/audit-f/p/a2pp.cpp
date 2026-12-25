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
void f(struct node *h, struct node *extra)
    CERASTES_REQUIRES(nodes(h) && h != NULL && nodes_count(h) == 3 && nodes(extra) && nodes_count(extra) == 1)
    CERASTES_ENSURES(nodes(h) && nodes_count(h) == 3)
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && n != NULL && 0 <= i && i <= 3 && nodes_count(n) == 3 - i)
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= 3, cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (i == 0 || nodes_count(n) == 3 - i))
  for (;;) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    if (next == NULL) {
      CERASTES_UNFOLD(nodes(next));
      break;
    }
    n = next;
    i++;
  }
  n->next = extra;
  CERASTES_FOLD(nodes(n));
}
