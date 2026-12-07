// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 4 (the pair row `a != b` per pair of list instances and the instances' block sites at a call and a return) and item 8: `stack_push_both` hands two stacks back with two non-null lists; `stack_push_both_twice` calls it twice, its `requires` saying both heads are not null, so the pair row holds at both calls
// Pre-registered from record 0071 item 4 and 8, before any run; verifies in both modes: two non-null lists are distinct by their two whole liveness cells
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

void stack_push_both_twice(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  stack_push_both(a, b, 1);
  stack_push_both(a, b, 2);
}
