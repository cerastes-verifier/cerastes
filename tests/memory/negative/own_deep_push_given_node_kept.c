// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_deep_push_given_node.c
// Pins: 0073 item 17 (C2) at a `return`: the second node of the list `s->head` owns is also handed back by the block site over `n`: the separation row of the second level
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

void push_onto_new_head(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL && cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) {
    abort();
  }
  h->next = n;
  h->value = 0;
  s->head = h;
}  // <- here
