// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_pair.c
// Pins: 0071 item 4: one stack passed twice: the second block site's held row fails after the first consumed the block (the pair row of the list instances is never reached first)
// Pre-registered from record 0071 item 4, before any run; one error: `permission` at the call of `stack_push_both` (held row of the block atom of `b`)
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

void stack_push_both(struct stack *a, struct stack *b, int value)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
{
  stack_push(a, value);
  stack_push(b, value);
}

void stack_double(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push_both(s, s, 1);  // <- here
}
