// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_if.c
// Pins: 0071 item 6, the condition of an `if` over a node that may be null: `if (n->value > 0)` reads through a possibly null `n`: one `null-dereference` at the `if`
// Pre-registered from record 0071 item 6, before any run; one error: `null-dereference` at the `if` line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_sign(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->value > 0) {  // <- here
    return 1;
  }
  return 0;
}

int node_positive(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n != NULL && n->value > 0) {
    return 1;
  }
  return 0;
}

int stack_sign(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h->value > 0) {
    return 1;
  }
  return 0;
}
