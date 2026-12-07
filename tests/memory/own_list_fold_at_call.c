// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 at a call: `stack_adopt` builds a node by hand and stores it in `s->head`, then calls `stack_push`, whose `requires` needs the list over `s->head`: it is not held, so cerastes folds the node one deep over the old list before the call
// Pre-registered from record 0071 item 8, before any run; verifies in both modes: the fold on demand at the call reads the node's cells and the held old list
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

void stack_adopt(struct stack *s, int value)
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
  stack_push(s, value);
}
