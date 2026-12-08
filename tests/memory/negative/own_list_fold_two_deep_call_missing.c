// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep_call.c
// Pins: 0071 item 8 and the listed limit at a call: without the written fold `stack_push(s, v)` finds `n` open over a nested list that is not held (`m` is open): the call's fold on demand fails its nested held row, `permission` at the call
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the call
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

void stack_touch_second_then_push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = v;
  }
  stack_push(s, v);  // <- here
}
