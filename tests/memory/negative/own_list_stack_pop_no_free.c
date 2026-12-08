// expect: error leak @ L50
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6: the pop moves the rest to `s->head` but never frees the node the `unfold` opened: its block is a token the function still owns at the `return`
// Pre-registered from record 0071 item 6, before any run; one error: `leak` at the `return` (the node's allocation)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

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

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = s->head;
  int result = head->value;
  s->head = head->next;
  return result;
}  // <- here

void stack_push_pop(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, value);
  stack_pop(s);
}
