// expect: error precondition @ L119
// mode: c23, c++20
// main pops the one value it pushed, then pops again: stack_pop requires a stack with a value in it.
// Derived from tests/memory/negative/sum_full_main_third_pop.c.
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

// tag::create[]
struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_values(r) == cerastes_seq_empty(int))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(stack(s));
  return s;
}
// end::create[]

// tag::push[]
void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s))))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(stack(s));
}
// end::push[]

// tag::pop[]
int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1) && r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0))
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

// tag::dispose[]
void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_values(s) == cerastes_seq_empty(int))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  CERASTES_CHECK(head == NULL);
  if (head != NULL) {
    abort();
  }
  free(s);
}
// end::dispose[]

// tag::main[]
int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  int first = stack_pop(s);
  int second = stack_pop(s);
  (void)first;
  (void)second;
  stack_dispose(s);
  return 0;
}
// end::main[]
// end::source[]
