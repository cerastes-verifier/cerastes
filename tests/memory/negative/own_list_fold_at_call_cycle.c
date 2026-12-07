// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_fold_at_call.c
// Pins: 0071 items 7 and 8 at a call: the hand-built node points to itself, so the fold the call needs must hold the list `n->next` owns, which is the node itself
// Pre-registered from record 0071 items 7 and 8, before any run; one error: `permission` at the call of `stack_push` ("… without holding the list `n->next` owns"); the store `n->next = n` passes the value rule by its first disjunct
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

void stack_adopt(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = n;
  n->value = value;
  s->head = n;
  stack_push(s, value);  // <- here
}
