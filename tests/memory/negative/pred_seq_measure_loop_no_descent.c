// expect: error termination @ L59
// mode: c23, c++20
// twin: tests/memory/pred_seq_loop_dispose.c
// Pins: 0074 item 9 (a length measure that does not descend): the body unfolds and folds `nodes(n)` without advancing, so `cerastes_seq_len(node_values(n))` is the same after an iteration; one error, `termination` at the loop's `decreases`
// Pre-registered from record 0074 (Part B), before any run: one error: `termination` at the `decreases` line
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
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

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(rest))))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void nodes_dispose_bounded(struct node *head)
    CERASTES_REQUIRES(nodes(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_len(node_values(n)) <= cerastes_seq_len(cerastes_old_value(node_values(head))))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    if (next == NULL) { abort(); }
    CERASTES_FOLD(nodes(n));
  }
  CERASTES_UNFOLD(nodes(n));
}
