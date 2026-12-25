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
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *m = h;
  int o = 0;
  CERASTES_INVARIANT(nodes(m) && 0 <= o && o <= INT_MAX - nodes_count(m))
  CERASTES_DECREASES(nodes_count(m))
  CERASTES_KEEPS(nodes_count(m) <= INT_MAX - o, true)
  while (m != NULL) {
    struct node *n = m;
    int i = 0;
    CERASTES_GHOST(int c0 = nodes_count(m));
    CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == c0)
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
    while (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
      if (i == k) return 1;
      if (i == k + 0 && k > 5) break;
    }
    if (i == 7) return 2;
    if (n == NULL && i == 8) break;
    CERASTES_UNFOLD(nodes(m));
    m = m->next;
    o++;
    if (o == 5) return 3;
    if (o == 6) continue;
    if (o == 9) break;
  }
  (void)o;
  return 0;
}
