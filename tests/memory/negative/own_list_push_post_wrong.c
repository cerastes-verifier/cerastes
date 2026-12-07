// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4: `stack_push` claims the head is null after the push
// Pre-registered from record 0071 item 4, before any run; one error: `postcondition` at the closing brace (the fold rows of the hand-over pass)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head == NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}  // <- here
