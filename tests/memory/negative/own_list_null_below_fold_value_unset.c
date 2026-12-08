// expect: error uninitialized @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_null_below_fold.c
// Pins: 0071 items 8 and 9 (question 563): the written fold of a node over a NULL `next` whose `value` was never written
// Pre-registered from record 0071 items 8 and 9 (question 563), before any run; one error: `uninitialized` at the `fold` ("folds the list `n` owns while `n->value` has no value"); held until Part B
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_set_single(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  (void)value;
  CERASTES_FOLD(cerastes_owns_block(n));  // <- here
  s->head = n;
}
