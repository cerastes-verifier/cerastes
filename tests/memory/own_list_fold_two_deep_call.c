// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 6, 8 and 9 at a call: two nodes open (`n` by the declaration of `m`, `m` by the write `m->value = v`), the written `CERASTES_FOLD(cerastes_owns_block(m))` closes `m`, and `stack_push(s, v)`'s held row on the list `s->head` owns folds `n` one node deep over it (on the path where `m` is null `n`'s `next` is the null instance)
// Pre-registered from record 0071 items 6, 8 and 9, before any run; verifies in both modes once Part B builds items 6 and 9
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

void stack_touch_second_then_push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = v;
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  stack_push(s, v);
}
