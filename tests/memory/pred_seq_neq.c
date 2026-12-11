// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 2 and 8 (`!=` and `==` of a getter application with a sequence expression, in a `requires` and in `check`s): `nodes_pop` requires `node_values(n) != empty` (the non-null head follows from the getter's value), its `ensures` is `== _drop(old, 1)`, `main` checks a non-empty list, pops it and checks the rest is empty
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twin: negative/pred_seq_neq_wrong.c). UNSURE: that `node_values(n) != empty` gives `n != NULL` for the read of `n->next` (as `0 < nodes_count(n)` does for the integer getter, pred_rec_get_nodes.c) ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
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

struct node *nodes_pop(struct node *n)
    CERASTES_REQUIRES(nodes(n) && node_values(n) != cerastes_seq_empty(int))
    CERASTES_ENSURES(r, nodes(r) && node_values(r) == cerastes_seq_drop(cerastes_old_value(node_values(n)), 1))
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_free_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && node_values(n) == cerastes_seq_empty(int))
{
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

void check_content_1(struct node *l)
    CERASTES_REQUIRES(nodes(l) && node_values(l) != cerastes_seq_empty(int))
    CERASTES_ENSURES(nodes(l) && node_values(l) == cerastes_old_value(node_values(l)))
{
  (void)l;
}

void check_content_2(struct node *r)
    CERASTES_REQUIRES(nodes(r) && node_values(r) == cerastes_seq_empty(int))
    CERASTES_ENSURES(nodes(r) && node_values(r) == cerastes_old_value(node_values(r)))
{
  (void)r;
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *l = nodes_cons(a, 3);
  check_content_1(l);
  struct node *r = nodes_pop(l);
  check_content_2(r);
  nodes_free_empty(r);
  return 0;
}
