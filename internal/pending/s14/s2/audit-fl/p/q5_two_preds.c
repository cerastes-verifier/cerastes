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
struct item { struct item *nx; long v; };
CERASTES_PREDICATE bool items(struct item *n);
CERASTES_PURE int items_count(struct item *n)
    CERASTES_REQUIRES(items(n)) CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX) CERASTES_DECREASES(items(n))
{ return cerastes_unfolding(items(n), n == NULL ? 0 : 1 + items_count(n->nx)); }
CERASTES_PREDICATE bool items(struct item *n)
{ return n == NULL || (cerastes_owns_block(n) && items(n->nx) && items_count(n->nx) < INT_MAX); }
int f(struct node *h, struct item *g)
    CERASTES_REQUIRES(nodes(h) && items(g))
    CERASTES_ENSURES(r, nodes(h) && items(g))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, true)
  while (n != NULL) { CERASTES_UNFOLD(nodes(n)); n = n->next; i++; }
  struct item *m = g;
  i = 0;
  CERASTES_INVARIANT(items(m) && 0 <= i && i <= INT_MAX - items_count(m))
  CERASTES_DECREASES(items_count(m))
  CERASTES_KEEPS(items_count(m) <= INT_MAX - i, true)
  while (m != NULL) { CERASTES_UNFOLD(items(m)); m = m->nx; i++; }
  return i;
}
