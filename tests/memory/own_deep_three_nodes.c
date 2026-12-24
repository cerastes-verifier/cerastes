// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: three nodes open at the return (the depth is three): the third one is written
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
  return m->value;
}
