// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep_missing.c
// Pins: 0073 item 17, the nested cell row: the callee takes the second node's `value` cell and does not give it back, so the node's block is held and one of its cells is not
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void take_value(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  *p = 2;
}

void stack_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = 1;
    take_value(&m->value);
  }
}  // <- here
