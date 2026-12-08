// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep.c
// Pins: 0071 item 9: the folds in the wrong order: `CERASTES_FOLD(cerastes_owns_block(n))` while `m` is still open: the fold's nested held row ("folds the list `n` owns without holding the list `n->next` owns") fails, `permission` at that `fold`
// Pre-registered from record 0071 item 9, before any run; one error: `permission` at the first `fold`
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
  CERASTES_FOLD(cerastes_owns_block(n));  // <- here
  CERASTES_FOLD(cerastes_owns_block(m));
  return v;
}
