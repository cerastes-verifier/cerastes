// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_limit_load_deref.c
// Pins: 0073 item 18: the chain's first link may be null (`requires` no longer says `s->head != NULL`): the read's own null row, not `permission`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int v = s->head->value;  // <- here
  return v;
}
