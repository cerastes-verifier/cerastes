// expect: error leak @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 12: `stack_forget` overwrites the head with null: the old list instance is held, not null and not `s->head`'s value
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the closing brace (the list instance over the old head); the store of null has no row of the value rule
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_forget(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->head = NULL;
}  // <- here
