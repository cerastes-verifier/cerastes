// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 (question 563): a node whose owning member was stored NULL is handed over with no written fold: the fold on demand folds the null instance below it first (`fold acc(P(null), write)`, no row), then the node; `stack_set_single` replaces an empty stack's head by one node whose `next` is NULL
// Pre-registered from record 0071 item 8 (question 563), before any run; verifies in both modes (S58 found the nested row failing without the null instance; the owner said build it)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_set_single(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  s->head = n;
}
