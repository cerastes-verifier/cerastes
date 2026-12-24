// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17, the opener by a store of a call's result into a link: the new node has no variable, the fold on demand closes it below `n`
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
}
