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
void f(struct node *h, int c)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(nodes(h))
{
  struct node *m = h;
  CERASTES_INVARIANT(nodes(m))
  CERASTES_DECREASES(nodes(m))
  CERASTES_KEEPS(nodes_count(m) <= INT_MAX, true)
  while (m != NULL) {
    struct node *n = m;
    int i = 0;
    CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
    while (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
    }
    (void)i;
    if (c > 0) {
      CERASTES_UNFOLD(nodes(m));
      m = m->next;
    }
  }
}
