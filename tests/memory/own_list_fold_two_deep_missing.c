// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: a reader two nodes deep with no written fold: the return's fold on demand closes `n` and, below it, `m`; kept under its old name (the written form is own_list_fold_two_deep.c)
// Verifies since 0073 item 17 (S13); it pinned the one-node limit before (answer 1203)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = m->value;
  return v;
}
