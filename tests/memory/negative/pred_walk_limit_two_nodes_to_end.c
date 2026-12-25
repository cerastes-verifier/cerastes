// expect: error leak @ L49
// mode: c23, c++20
// twin: tests/memory/pred_walk_keeps_nothing.c
// Pins: 0077 items 5 and 14 and Not built (two nodes in one iteration): the cursor is left null behind a second node that was opened and closed again, so only the link row before the step's wand can refuse it (without the row the step's script takes the second node's instance from outside the wand and the program verifies)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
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

void nodes_walk_pair(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS()
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    if (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      struct node *last = n->next;
      if (last != NULL) {
        abort();
      }
      CERASTES_FOLD(nodes(n));
      n = last;
      CERASTES_FOLD(nodes(n));
    }
  }
}
