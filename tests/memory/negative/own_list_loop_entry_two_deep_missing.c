// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_loop_entry_two_deep.c
// Pins: 0071 items 8 and 9 at a loop's entry: the same without the written `fold`: `m` is still open when the loop begins, the entry's fold on demand finds the nested list `n->next` owns not held: `permission` at the invariant clause ("... cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond")
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the invariant line (UNSURE: the line is the invariant clause, as the entry row of pred_loop_hold_entry_not_held.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_second_then_dispose(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  int v = 0;
  if (m != NULL) {
    v = m->value;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return v;
}

