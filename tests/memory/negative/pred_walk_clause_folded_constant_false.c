// expect: error invariant-entry @ L38
// expect: error invariant-preserved @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_folded_constant.c
// Pins: 0077 item 11: the fact over a folded constant divisor is checked: half the length plus its remainder is not above 100 where the length is below 100
// Written after probes of the same shapes (S14 session 2); the second row was set after the first run: the false fact is asked where the loop begins and when an iteration ends (record item 12)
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

void nodes_walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))
{
  struct node *n = head;
  CERASTES_GHOST(cerastes_seq(int) done = cerastes_seq_empty(int));
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_concat(done, node_values(n)) == cerastes_old_value(node_values(head)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)) && (cerastes_seq_len(node_values(n)) >= 100 || cerastes_seq_len(node_values(n)) / 2 + cerastes_seq_len(node_values(n)) % 2 > 100) && (cerastes_seq_len(node_values(n)) >= 100 || cerastes_seq_len(node_values(n)) / (1 + 1) < 50))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    int v = n->value; (void)v;
    CERASTES_GHOST(done = cerastes_seq_concat(done, cerastes_seq_of(int, v)));
    n = n->next;
  }
}
