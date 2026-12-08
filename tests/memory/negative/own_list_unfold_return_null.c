// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_return.c
// Pins: 0071 item 6, a `return` over a node that may be null: one `null-dereference` at the `return`
// Pre-registered from record 0071 item 6, before any run; one error: `null-dereference` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_get(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n->value;  // <- here
}

int stack_get(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  return h->value;
}
