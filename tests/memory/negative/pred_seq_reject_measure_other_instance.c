// expect: rejected cerastes-unsupported_annotation @ L58
// mode: c23, c++20
// twin: tests/memory/pred_seq_loop_dispose.c
// Pins: 0074 item 9 (as pred_loop_reject_measure_other_instance.c, home M8): `cerastes_seq_len(node_values(m))` over an instance the loop's invariant does not hold; refused
// Pre-registered from record 0074 (Part B), before any run: one rejection: `unsupported_annotation` at the `decreases` line (UNSURE: the tag is the edg-backend's)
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

void loop_other(struct node *n, struct node *m)
    CERASTES_REQUIRES(nodes(n) && nodes(m) && n != m)
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(m)))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  (void)m;
}
