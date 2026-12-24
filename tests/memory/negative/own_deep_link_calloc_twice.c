// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_deep_link_calloc.c
// Pins: a second `calloc` into the same link drops the first block: the nested fold takes only what the links point to, so the first block is a leak
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_add_zeroed_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    return;
  }
  n->next = (struct node *)calloc(1, sizeof(struct node));
  if (n->next == NULL) {
    abort();
  }
  n->next = (struct node *)calloc(1, sizeof(struct node));
}  // <- here
