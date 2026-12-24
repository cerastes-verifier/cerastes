// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep_missing.c
// Pins: 0073 item 17, the nested liveness row: the callee keeps a part of the third node's liveness, so at the return the nested fold of the second node does not hold the whole liveness of its link
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void keep_live(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}

void stack_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = 1;
    struct node *k = m->next;
    if (k != NULL) {
      keep_live(k);
    }
  }
}  // <- here
