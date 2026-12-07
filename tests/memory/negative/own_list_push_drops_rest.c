// expect: error leak @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 items 8 and 12: the push links the new node to null: the old list stays held but is not `s->head`'s any more, so the exemption `x == s->head` does not cover it
// Pre-registered from record 0071 items 8 and 12, before any run; one error: `leak` at the closing brace (the fold on demand of the new node over a null `next` has no row; the old list instance is held and not exempt)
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
  n->next = NULL;
  n->value = value;
  s->head = n;
}  // <- here
