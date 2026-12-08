// expect: error leak @ L69
// mode: c23, c++20
// twin: tests/memory/own_list_stack.c
// Pins: 0071 items 11 and 12 (port.md: "without the loop, `free(s)` leaves the list held"): the consumer's `stack_dispose` without its loop frees the header and drops the list `s->head` owns: `leak` at the closing brace
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the closing brace of `stack_dispose` (as negative/own_list_loop_stack_dispose_no_loop.c)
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
  free(head);
  return result;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  free(s);
}  // <- here

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}
