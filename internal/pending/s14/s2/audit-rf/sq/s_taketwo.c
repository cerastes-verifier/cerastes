// Pins: 0077 items 2 and 11: the contents carried over a sequence getter and a ghost prefix
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void nodes_walk(struct node *head, int k)
    CERASTES_REQUIRES(nodes(head) && 0 <= k)
    CERASTES_ENSURES(nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))
{
  struct node *n = head;
  CERASTES_GHOST(cerastes_seq(int) done = cerastes_seq_empty(int));
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_concat(done, node_values(n)) == cerastes_old_value(node_values(head)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)) && ((k == 0 || (cerastes_seq_len(node_values(n)) < 2 || cerastes_seq_len(cerastes_seq_take(node_values(n), 1 + 1)) == 2))))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    int v = n->value;
    CERASTES_GHOST(done = cerastes_seq_concat(done, cerastes_seq_of(int, v)));
    n = n->next;
  }
}
