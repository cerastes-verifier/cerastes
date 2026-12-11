// expect: error permission @ L66
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 (home M8; the strict pair row stays at a call and in a contract): `nodes_pair(a, b)` holds `nodes(a) && nodes(b) && a != b` and states the lists' sequences unchanged; both arguments are null lists (`nodes(NULL)` twice is feasible and sound); one error, `permission` at the call, a PINNED FALSE ALARM that a later row (M8) may accept (as pred_rec_pair_two_nulls.c, with sequence getters in the callee's `ensures`)
// Pre-registered from record 0074 (Part B), before any run: one error: `permission` at the call line (UNSURE: the callee's `a != b` may print as a `precondition` too, as it does in pred_rec_pair_two_nulls.c: that test registers `permission` only)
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

void nodes_pair(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b)
    CERASTES_ENSURES(nodes(a) && nodes(b) && node_values(a) == cerastes_old_value(node_values(a)))
{
  (void)a;
  (void)b;
}

void pair_two_nulls(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  nodes_pair(a, b);  // <- here
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}
