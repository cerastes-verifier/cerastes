// expect: error postcondition @ L45
// mode: c23, c++20
// twin: tests/memory/pred_walk_keeps_nothing.c
// Pins: 0077 item 11: what `()` carries is nothing: the contents are not known after the walk, so an `ensures` of them fails (a listed limit; fails closed)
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

bool nodes_has_zero(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))
{
  struct node *n = head;
  bool found = false;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS()
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value == 0) {
      found = true;
    }
    n = n->next;
  }
  return found;  // <- here
}
