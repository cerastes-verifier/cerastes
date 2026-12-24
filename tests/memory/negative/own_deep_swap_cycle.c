// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_deep_swap_first_two.c
// Pins: the swap without `n->next = m->next` (the rest is null, so nothing is dropped): the two nodes point to each other: a cycle of two, `permission` at the held row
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

void stack_swap(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  if (n == NULL) {
    return;
  }
  struct node *m = n->next;
  if (m == NULL) {
    return;
  }
  struct node *k = m->next;
  if (k != NULL) {
    return;
  }
  m->next = n;
  s->head = m;
}  // <- here
