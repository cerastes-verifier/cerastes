// expect: error uninitialized @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8: the node's `value` is never written: the fold on demand at the return reads its flag
// Pre-registered from record 0071 item 8, before any run; one error: `uninitialized` at the closing brace ("folds the node `s->head` points to while `n->value` has no value")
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
  (void)value;
  s->head = n;
}  // <- here
