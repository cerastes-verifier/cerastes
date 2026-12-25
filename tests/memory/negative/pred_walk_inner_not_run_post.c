// expect: error postcondition @ L57
// mode: c23, c++20
// twin: tests/memory/pred_walk_inner_not_run.c
// Pins: 0077 item 9: the same two walks with an `ensures` that says the list holds a node, against the `requires`
// Pre-registered from record 0077 (S14 session 2), before this file's first run; an outcome is a prediction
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

void nodes_rounds(struct node *head)
    CERASTES_REQUIRES(nodes(head) && head == NULL)
    CERASTES_ENSURES(nodes(head) && head != NULL)
{
  struct node *n = head;
  int k = 0;
  CERASTES_INVARIANT(nodes(n) && n == NULL && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  CERASTES_KEEPS()
  while (k < 10) {
    struct node *u = NULL;
    if (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      u = n->next;
      CERASTES_INVARIANT(nodes(u))
      CERASTES_DECREASES(cerastes_seq_len(node_values(u)))
      CERASTES_KEEPS()
      while (u != NULL) {
        CERASTES_UNFOLD(nodes(u));
        u = u->next;
      }
      n = n->next;
    }
    if (u != NULL) {
      k = 9;
    }
    k++;
  }
}
