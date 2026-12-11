// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 5, 8 (a push contract over an entry value): `stack_values(s) == _concat(_of(int, value), old(stack_values(s)))` under `len < INT_MAX` (the `fold` row of `nodes`' clause), with `create_stack`, `stack_pop`, `stack_dispose`, and `main` that pushes twice and checks the stack's sequence `[20, 10]` before popping both
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twins: negative/pred_seq_push_swapped.c, pred_seq_push_no_bound.c) ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && cerastes_seq_len(node_values(rest)) < INT_MAX)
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

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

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

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && cerastes_seq_len(stack_values(s)) < INT_MAX)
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

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_values(s) == cerastes_seq_empty(int))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  if (head != NULL) {
    abort();
  }
  free(s);
}

void check_content_1(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_values(s) == cerastes_seq_of(int, 20, 10))
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)))
{
  (void)s;
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  check_content_1(s);
  int r1 = stack_pop(s);
  int r2 = stack_pop(s);
  (void)r1;
  (void)r2;
  stack_dispose(s);
  return 0;
}
