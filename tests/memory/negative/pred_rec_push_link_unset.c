// expect: error permission @ L55
// expect: error uninitialized @ L55
// mode: c23, c++20
// twin: tests/memory/pred_rec_stack.c
// Pins: 0070 items 1 and 6 (a link is an ordinary block atom leaf that writes a pointer: its flag is a row of `fold`)
// Pre-registered from record 0070 items 1 and 6, before any run (question-160 correction after the first run: the unset link leaves the nested instance's value unknown, so the nested held row fails too, `permission`, at the same `fold`); one error: `uninitialized` at `fold nodes(n)`: `n->next` was never written; `n->value` was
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
  n->value = value;
  s->head = n;
  CERASTES_FOLD(nodes(n));  // <- here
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
  CERASTES_UNFOLD(nodes(head));
  if (head != NULL) {
    abort();
  }
  free(s);
}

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
