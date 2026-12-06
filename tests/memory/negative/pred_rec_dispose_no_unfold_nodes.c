// expect: error leak @ L100
// mode: c23, c++20
// twin: tests/memory/pred_rec_stack.c
// Pins: 0070 item 7 (a null instance held at a function's end is reported: the `nodes(head)` of an empty stack, as VeriFast's `open nodes(0, _)` is needed)
// Pre-registered from record 0070 item 7, before any run; one error: `leak` at the closing brace of `stack_dispose_empty`: on the path where the head is null the instance `nodes(NULL)` is neither unfolded nor handed back (the non-null path aborts)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r))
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
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s))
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
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = 0;
  if (head != NULL) {
    result = head->value;
    s->head = head->next;
    free(head);
  } else {
    CERASTES_FOLD(nodes(head));
  }
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_swap(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(stack(a) && stack(b))
    CERASTES_ENSURES(stack(a) && stack(b))
{
  CERASTES_UNFOLD(stack(a));
  CERASTES_UNFOLD(stack(b));
  struct node *t = a->head;
  a->head = b->head;
  b->head = t;
  CERASTES_FOLD(stack(a));
  CERASTES_FOLD(stack(b));
}

void stack_dispose_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  if (head != NULL) {
    abort();
  }
  free(s);
}  // <- here

int main(void)
{
  struct stack *s = create_stack();
  struct stack *t = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_swap(s, t);
  stack_pop(t);
  stack_pop(t);
  stack_dispose_empty(s);
  stack_dispose_empty(t);
  return 0;
}
