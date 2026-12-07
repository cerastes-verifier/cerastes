// expect: error postcondition @ L34
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4: `stack_make_one` forgets the push and returns an empty stack
// Pre-registered from record 0071 item 4, before any run; one error: `postcondition` at the `return` (the null list instance over `r->head` is made with no row)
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

struct stack *stack_make_one(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = create_stack();
  (void)value;
  return s;  // <- here
}
