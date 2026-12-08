// expect: error permission @ L86
// mode: c23, c++20
// twin: tests/memory/own_list_stack.c
// Pins: 0071 item 11 and the hand-over: `main` pushes onto the stack after `stack_dispose(s)` has freed the header and the list: the call's `requires cerastes_owns_block(s)` finds no token for the block: `permission` at the call
// Pre-registered from record 0071 items 8 and 11, before any run; one error: `permission` at the call (as negative/own_list_push_node_freed.c's hand-over and negative/stack_use_after_dispose.c, record 0070)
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
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_dispose(s);
  stack_push(s, 30);  // <- here
  return 0;
}
