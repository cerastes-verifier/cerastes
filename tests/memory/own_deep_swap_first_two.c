// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: the first two nodes of a stack swapped with no written fold: the node that was second is now above the one that was first
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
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
  n->next = m->next;
  m->next = n;
  s->head = m;
}
