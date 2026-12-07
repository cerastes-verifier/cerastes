// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/own_list_node_reader.c
// Pins: 0071 item 8 at a call: the node `n` points to the stack's old list; `stack_push` then folds that list into a new node, so the list over `n->next` is no longer held, and the call of `node_value` cannot fold one node back (the old head's block token is inside the new node's list)
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the call of `node_value` (the fold on demand's token row: "`node_value` is called without owning the node `n->next` points to") First-run correction (question 160, the orchestrator's decision): the function ends with `abort();` after the failing call (its `ensures(false)` removes the end rows, which reported two follow-on errors at the closing brace: the list moved into `n` and leaked by `free(n)`, and the stack's list not held), and `node_value` carries the positive's frame.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}

int node_value(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value && n->next == cerastes_old(n->next))
{
  return n->value;
}

void stack_probe_moved(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = 7;
  stack_push(s, 1);
  node_value(n);  // <- here
  abort();
}
