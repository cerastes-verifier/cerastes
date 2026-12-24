// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep_call.c
// Pins: 0073 item 17 at a call: the second node `m` is freed before `stack_push` takes the list: the call's nested fold of `m` below `n` cannot take `m`'s block
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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

void stack_drop_second_then_push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = v;
    if (m->next == NULL) {
      free(m);
    }
  }
  stack_push(s, v);  // <- here
}
