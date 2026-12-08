// expect: error invalid-free @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 listed limit "a dereference that item 6 does not name" (pin, home M8; DECISION O2): `free(c ? head : head)` as the only use of `head`: no `unfold` is inserted for a conditional pointer expression, so the block is not whole (it is inside the list instance) and `free` fails closed, `invalid-free`
// Pre-registered from record 0071 item 6 and its listed limits and DECISION O2, before any run; one error: `invalid-free` at the `free`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_drop_head(struct stack *s, int c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *head = s->head;
  free(c ? head : head);  // <- here
}
