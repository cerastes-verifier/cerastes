// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_is_empty.c
// Pins: 0071 item 4: `stack_is_empty` returns the opposite of what it promises
// Pre-registered from record 0071 item 4, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && ((r != 0) == (s->head == NULL)))
{
  return s->head != NULL;  // <- here
}
