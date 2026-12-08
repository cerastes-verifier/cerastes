// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_expr.c
// Pins: 0071 item 6, an expression statement over a node that may be null: the contract is item 5's instance alone, so `n->value = v;` writes through a possibly null `n`: the guard `n != NULL` of the inserted `unfold` keeps it from failing, and the write is the user's `null-dereference`
// Pre-registered from record 0071 item 6, before any run; one error: `null-dereference` at the store
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_set(struct node *n, int v)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value = v;  // <- here
}

void stack_set_head(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *h = s->head;
  h->value = v;
}
