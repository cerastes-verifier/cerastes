// expect: error uninitialized @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_fold_at_call.c
// Pins: 0071 item 8 at a call: the hand-built node's `value` is never written before the call that needs the list over `s->head`
// Pre-registered from record 0071 item 8, before any run; one error: `uninitialized` at the call of `stack_push` ("`stack_push` is called while `n->value` has no value": the fold on demand's flags row stands before the call)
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

void stack_adopt(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  s->head = n;
  stack_push(s, value);  // <- here
}
