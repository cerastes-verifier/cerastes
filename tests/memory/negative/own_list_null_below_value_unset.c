// expect: error uninitialized @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_null_below.c
// Pins: 0071 item 8 (question 563): the same hand-over with the node's `value` never written: the null instance below is folded, the node's own flags row fails
// Pre-registered from record 0071 item 8 (question 563), before any run; one error: `uninitialized` at the closing brace ("folds the node `s->head` points to while `n->value` has no value")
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
  s->head = n;
}  // <- here
