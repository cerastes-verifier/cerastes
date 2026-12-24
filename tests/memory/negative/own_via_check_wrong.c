// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/own_via_check.c
// Pins: 0073 item 18: the check through the chain is false for some value
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `check` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_twice(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int a = s->head->value;
  CERASTES_CHECK(s->head->value == 0);  // <- here
  return a;
}
