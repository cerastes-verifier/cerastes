// expect: error postcondition @ L61
// mode: c23, c++20
// The ensures of stack_pop forgets the cerastes_seq_drop: it claims the values unchanged, but the pop removed the first one.
// Derived from tests/memory/pred_seq_stack_pop.c and its twin negative/pred_seq_stack_pop_drop_zero.c.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

// tag::struct[]
struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};
// end::struct[]

// tag::values[]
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
// end::values[]

// tag::stack[]
CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}
// end::stack[]

// tag::pop[]
int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)) && r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  s->head = head->next;
  free(head);
  CERASTES_FOLD(stack(s));
  return result;
}
// end::pop[]
// end::source[]
