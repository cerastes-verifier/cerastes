// expect: error postcondition @ L50
// mode: c23, c++20
// twin: tests/memory/pred_walk_contents_written_length.c
// Pins: 0077 items 7 and 11: the last node is written behind the walk and before the give-back: the contents of the whole list are not what they were, and the wand keeps no stale value
// Written from Audit F's program p/x2.c (S14 session 2), which ran on the frozen snapshot f1 before this file's first run; an outcome is a prediction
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

void nodes_set_last(struct node *head, int v)
    CERASTES_REQUIRES(nodes(head) && head != NULL)
    CERASTES_ENSURES(nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))
{
  struct node *n = head;
  CERASTES_GHOST(cerastes_seq(int) done = cerastes_seq_empty(int));
  CERASTES_INVARIANT(nodes(n) && n != NULL && cerastes_seq_concat(done, node_values(n)) == cerastes_old_value(node_values(head)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)))
  for (;;) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    if (next == NULL) {
      break;
    }
    int w = n->value;
    CERASTES_GHOST(done = cerastes_seq_concat(done, cerastes_seq_of(int, w)));
    n = next;
  }
  n->value = v;
  CERASTES_FOLD(nodes(n));
}
