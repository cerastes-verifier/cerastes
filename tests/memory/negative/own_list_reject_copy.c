// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 3 (home M8): `*t = *s` copies the owning member of a structure that holds a list; without a rule a list would be owned twice
// Pre-registered from record 0071 item 3, before any run; one rejection at the copy; UNSURE: the tag (`unsupported_expression`) and that the reader refuses before the contract rules
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_copy(struct stack *t, struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(t) && cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(t) && cerastes_owns_block(s))
{
  *t = *s;  // <- here
}
