// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/own_deep_three_nodes.c
// Pins: the second node's `next` is set to null: the open third node is below nothing, so no nested fold reaches it: a leak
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

int stack_third(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  if (n == NULL) {
    return 0;
  }
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  struct node *k = m->next;
  if (k == NULL) {
    return 0;
  }
  k->value = 3;
  m->next = NULL;
  return m->value;
}  // <- here
