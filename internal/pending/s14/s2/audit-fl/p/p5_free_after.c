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
struct box { struct node *a; struct node *b; };
CERASTES_PREDICATE bool box(struct box *x) { return cerastes_owns_block(x) && nodes(x->a) && nodes(x->b); }
int f(struct box *x)
    CERASTES_REQUIRES(box(x))
    CERASTES_ENSURES(r, box(x))
{
  CERASTES_UNFOLD(box(x));
  struct node *n = x->a;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; i++; }
  n = x->b;
  i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; i++; }
  CERASTES_FOLD(box(x));
  return i;
}
