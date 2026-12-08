// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_call_arg.c
// Pins: 0071 item 6, the call form over a node that may be null: the `unfold`'s guard keeps the null case away, and the callee's `requires` (the node's block site) fails for it: one `permission` at the call
// Pre-registered from record 0071 item 6, before any run; one error: `permission` at the call (the block atom's null row, as live_null_required.c); UNSURE: `precondition` is the other candidate
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_value(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value && n->next == cerastes_old(n->next))
{
  return n->value;
}

int node_value_param(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = node_value(n);  // <- here
  return v;
}

int stack_head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  int v = node_value(h);
  return v;
}
