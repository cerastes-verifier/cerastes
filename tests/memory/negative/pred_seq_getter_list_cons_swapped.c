// expect: error postcondition @ L52
// expect: error precondition @ L81
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_list.c
// Pins: 0074 item 8: `nodes_cons`'s `ensures` has the operands of `_concat` swapped: the body does not establish it (`postcondition` at its `return`), and `main`, which uses the swapped contract, fails its content check (`check`); one cause, two errors (as S60 `s60_b_push_swapped_fail.vpr`)
// Pre-registered from record 0074 (Part B), before any run: two errors: `postcondition` at the `return n;` line, `check` at the `CERASTES_CHECK` line of main ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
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
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_old_value(node_values(rest)), cerastes_seq_of(int, value)))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;  // <- here
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

void check_content_1(struct node *c)
    CERASTES_REQUIRES(nodes(c) && node_values(c) == cerastes_seq_of(int, 20, 10))
    CERASTES_ENSURES(nodes(c) && node_values(c) == cerastes_old_value(node_values(c)))
{
  (void)c;
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 10);
  struct node *c = nodes_cons(b, 20);
  check_content_1(c);  // <- here
  nodes_dispose(c);
  return 0;
}
