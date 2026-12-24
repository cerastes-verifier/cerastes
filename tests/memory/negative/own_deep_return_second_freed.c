// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_fold_two_deep_missing.c
// Pins: 0073 item 17: the second node `m` is freed, `n->next` dangles: at the return the nested fold of `m` below `n` cannot take `m`'s block (the block row of the nested level); a `return` hand-over
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_drop_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = m->value;
  if (m->next == NULL) {
    free(m);
  }
  return v;  // <- here
}
