// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep.c
// Pins: 0071 items 8 and 9 and the listed limit (more than one node open at a hand-over): the same reader without the written fold: the return's fold on demand closes `n` one node deep and its nested held row fails, `permission` ("returns without holding the list `n->next` owns: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond")
// Pre-registered from record 0071 items 8 and 9, before any run; one error: `permission` at the `return` (as own_list_create_chain_open.c); UNSURE whether a `leak` is also printed (Silicon normally stops a path at its first failing row)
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
  return v;  // <- here
}
