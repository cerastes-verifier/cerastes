#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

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

void nodes_two(struct node *b, int rounds, int stop)
    CERASTES_REQUIRES(nodes(b) && 0 <= rounds)
    CERASTES_ENSURES(nodes(b))
{
  int k = 0;
  CERASTES_INVARIANT(nodes(b) && 0 <= k && k <= rounds)
  CERASTES_DECREASES(rounds - k)
  while (k < rounds) {
    struct node *q = b;
    CERASTES_INVARIANT(nodes(q))
    CERASTES_DECREASES(nodes_count(q))
    CERASTES_KEEPS()
    while (q != NULL) {
      CERASTES_UNFOLD(nodes(q));
      if (stop == 4) return;
      q = q->next;
      if (stop == 1) break;
      if (stop == 2) return;
    }
    if (stop == 3) return;
    k++;
  }
}
